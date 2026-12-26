"""Check the packaged JavaScript API and member bytes against the project inputs."""
import json
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts"))
import mext

DRIVER = Path(sys.argv.pop(1))
RF24 = Path(sys.argv.pop(1))
PROJECTS = {
    "modbus-rtu": (ROOT / "extensions/modbus-rtu", "industrial_modbus_rtu", 11),
    "lora": (ROOT / "extensions/lora", "industrial_lora_p2p", 17),
    "nrf24": (ROOT / "extensions/nrf24", "industrial_nrf24_p2p", 8),
    "oled": (ROOT / "extensions/oled", "industrial_oled_sh1106", 17),
    "industrial-probe": (ROOT / "docs/prototype", "industrial_probe_scratch", 3),
}


class PackagingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(temp.cleanup)
        cls.output = Path(temp.name)
        for mode in ("build", "check", "probe"):
            subprocess.run(
                [sys.executable, mext.__file__, mode, str(cls.output), str(DRIVER), str(RF24)],
                check=True,
            )

    def test_runtime_matches_definitions(self):
        for name, (directory, extension_id, count) in PROJECTS.items():
            with self.subTest(extension=name), ZipFile(self.output / f"{name}.mext") as package:
                entry = self.output / "entry.cjs"
                entry.write_bytes(package.read("index.js"))
                runtime = subprocess.check_output(
                    ["node", str(Path(__file__).with_name("inspect-runtime.cjs")), str(entry)],
                    text=True,
                )
                info, events = json.loads(runtime)
                manifest = json.loads(package.read("manifest.json"))
                definition = json.loads((directory / "blocks/definition.json").read_bytes())
                category = definition["category"]
                self.assertEqual(manifest["id"], extension_id)
                self.assertEqual(info["id"], extension_id)
                self.assertEqual(manifest["version"], definition["version"])
                self.assertEqual(info["version"], manifest["version"])
                self.assertEqual(manifest["targets"], ["arduino_uno"])
                self.assertEqual([target["name"] for target in info["targets"]], manifest["targets"])
                self.assertEqual(manifest["codeTypes"], ["arduinoc"])
                self.assertEqual(info["codeTypes"], manifest["codeTypes"])
                self.assertEqual(info["platform"], ["mblockpc"])
                self.assertIs(manifest["device"], False)
                self.assertEqual(manifest["main"], f"{extension_id}/index.js")
                self.assertEqual(len(info["categories"]), 1)
                runtime_category = info["categories"][0]
                self.assertEqual(runtime_category["name"], category["id"])
                self.assertEqual(runtime_category["colors"][0], category["color"])
                self.assertEqual(runtime_category["blockIcon"]["src"], manifest["iconURL"])
                self.assertEqual(package.read(manifest["iconURL"].split("/", 1)[1]),
                                 (directory / category["icon"]).read_bytes())
                self.assertEqual(package.read(manifest["coverURL"][2:]),
                                 (directory / category["icon"]).read_bytes())

                opcodes = [block["id"] for block in definition["blocks"]]
                self.assertEqual(len(set(opcodes)), count)
                self.assertEqual([block["opcode"] for block in runtime_category["blocks"]], opcodes)
                for source, block in zip(definition["blocks"], runtime_category["blocks"]):
                    self.assertEqual(block["blockType"], source["type"].lower())
                    self.assertEqual(list(block["arguments"]), [entry["name"] for entry in source["inputs"]])
                    for argument in source["inputs"]:
                        self.assertEqual(block["arguments"][argument["name"]], {
                            "type": argument["type"].lower(), "defaultValue": argument["default"],
                        })
                    self.assertEqual(block["codes"]["arduinoc"], {
                        "code": source["code"], "sections": {"include": [definition["header"]]},
                    })
                qualified = [f"{extension_id}.{opcode}" for opcode in opcodes]
                self.assertEqual(info["disabledOnline"], qualified)
                self.assertEqual(events, [["disable", qualified], ["enable", qualified], ["disable", qualified]])
                self.assertEqual(info["mustLoginBlocks"], [])
                self.assertEqual(info["disabledOffline"], [])
                self.assertEqual(set(info["translationMap"]), {"en", "it"})
                for language in ("en", "it"):
                    source = json.loads((directory / f"locales/{language}.json").read_bytes())
                    translations = json.loads(package.read(f"i18n/{language}.json"))
                    self.assertEqual(info["translationMap"][language], translations)
                    self.assertEqual(translations["extensionName"], source["name"])
                    self.assertEqual(manifest["name"][language], source["name"])
                    self.assertEqual(translations[category["id"]], source["category"])
                    for opcode, label in source["blocks"].items():
                        self.assertEqual(translations[opcode], re.sub(r"@(\w+)", r"[\1]", label))

    def test_contents_allowlist_and_upload_sources(self):
        for name, (directory, _, _) in PROJECTS.items():
            with self.subTest(extension=name), ZipFile(self.output / f"{name}.mext") as package:
                expected = {f"src/{path.name}": path.read_bytes() for path in (directory / "src").iterdir()}
                licenses = {"LICENSE": (ROOT / "LICENSE").read_bytes()}
                if name == "lora":
                    expected["src/IndustrialLoRa.h"] = expected["src/IndustrialLoRa.h"].replace(
                        b"<LoRa.h>", b'"IndustrialLoRaDriver.h"'
                    )
                    expected["src/IndustrialLoRaDriver.h"] = (DRIVER / "src/LoRa.h").read_bytes()
                    expected["src/IndustrialLoRaDriver.cpp"] = (DRIVER / "src/LoRa.cpp").read_bytes().replace(
                        b"<LoRa.h>", b'"IndustrialLoRaDriver.h"'
                    )
                    licenses["LICENSE-LoRa"] = (DRIVER / "LICENSE").read_bytes()
                if name == "nrf24":
                    expected["src/IndustrialNrf24.h"] = expected["src/IndustrialNrf24.h"].replace(
                        b"<RF24.h>", b'"IndustrialNrf24_RF24.h"'
                    )
                    for path in ("RF24.cpp", "RF24.h", "RF24_config.h", "nRF24L01.h"):
                        content = re.sub(
                            rb'#include "((?:RF24|RF24_config|nRF24L01)\.h)"',
                            rb'#include "IndustrialNrf24_\1"', (RF24 / path).read_bytes(),
                        )
                        expected[f"src/IndustrialNrf24_{path}"] = re.sub(
                            rb'#include "(utility/[^"]+)"', rb'#include <\1>', content
                        )
                    licenses["LICENSE-RF24"] = (RF24 / "LICENSE").read_bytes()
                members = {
                    "index.js", "manifest.json", "imgs/category.svg", "res/category.svg",
                    "i18n/en.json", "i18n/it.json", *expected, *licenses,
                }
                self.assertEqual(sorted(package.namelist()), sorted(members))
                entry = self.output / "sources.cjs"
                entry.write_bytes(package.read("index.js"))
                info, _ = json.loads(subprocess.check_output(
                    ["node", str(Path(__file__).with_name("inspect-runtime.cjs")), str(entry)], text=True,
                ))
                middleware, = info["targets"][0]["options"]["upload"]["middlewares"]
                self.assertEqual(middleware["name"], "arduino")
                sources = middleware["params"]["sources"]
                self.assertEqual(sources, [
                    {"filename": path, "code": code.decode()} for path, code in sorted(expected.items())
                ])
                for path, content in (expected | licenses).items():
                    self.assertEqual(package.read(path), content)

    def test_rebuild_is_byte_identical(self):
        before = {name: (self.output / f"{name}.mext").read_bytes() for name in PROJECTS}
        for mode in ("build", "probe"):
            subprocess.run([sys.executable, mext.__file__, mode, str(self.output), str(DRIVER), str(RF24)], check=True)
        for name, content in before.items():
            self.assertEqual((self.output / f"{name}.mext").read_bytes(), content)

    def test_validator_rejects_modified_members(self):
        expected = mext.make_members(PROJECTS["modbus-rtu"][0], DRIVER)
        path = self.output / "modified.mext"
        mext.write_mext(path, expected | {"unexpected.txt": b"unexpected member"})
        with self.assertRaisesRegex(ValueError, "unexpected MEXT members"):
            mext.validate(path, expected)
        mext.write_mext(path, expected | {"manifest.json": b"{}"})
        with self.assertRaisesRegex(ValueError, "differs from the inputs: manifest.json"):
            mext.validate(path, expected)

    def test_packaging_rejects_missing_header(self):
        directory = PROJECTS["modbus-rtu"][0]
        definition, locales = mext.read_extension(directory)
        definition["header"] = '"src/Absent.h"'
        with patch.object(mext, "read_extension", return_value=(definition, locales)):
            with self.assertRaisesRegex(ValueError, "missing header"):
                mext.make_members(directory, DRIVER)


if __name__ == "__main__":
    unittest.main(verbosity=2)
