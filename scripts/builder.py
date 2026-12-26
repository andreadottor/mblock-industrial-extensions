"""Validate project definitions and prepare Extension Builder inputs.

The compiled fixtures substitute the documented placeholders locally. Makeblock
owns the actual desktop transcoder and official export.
"""
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXTENSIONS = ("modbus-rtu", "lora", "nrf24", "oled")
RF24_FILES = ("RF24.cpp", "RF24.h", "RF24_config.h", "nRF24L01.h")
PLACEHOLDER = re.compile(r"/\*\{([A-Z][A-Z0-9]*)\}\*/")
LABEL_ARGUMENT = re.compile(r" @([A-Z][A-Z0-9]*)\b")


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def read_extension(directory):
    definition = read_json(directory / "blocks/definition.json")
    locales = {lang: read_json(directory / f"locales/{lang}.json") for lang in ("en", "it")}
    blocks = definition["blocks"]
    ids = {block["id"] for block in blocks}
    require(len(ids) == len(blocks), f"Duplicate opcodes in {directory}")
    require((directory / definition["category"]["icon"]).is_file(), "Missing category icon")
    for lang in locales:
        require(locales[lang]["blocks"].keys() == ids, f"Missing or extra {lang} block labels")
    for block in blocks:
        opcode = block["id"]
        names = [entry["name"] for entry in block["inputs"]]
        require(re.fullmatch(r"[a-z][A-Za-z0-9]*", opcode), f"Invalid opcode {opcode}")
        require(len(names) == len(set(names)), f"Repeated input name in {opcode}")
        require(PLACEHOLDER.findall(block["code"]) == names, f"Invalid code placeholders in {opcode}")
        require(block["type"] in ("Command", "Number", "String", "Boolean"), f"Invalid shape in {opcode}")
        for lang in locales:
            require(LABEL_ARGUMENT.findall(locales[lang]["blocks"][opcode]) == names,
                    f"Invalid {lang} argument markers in {opcode}")
        for entry in block["inputs"]:
            expected = str if entry["type"] == "String" else (int, float)
            require(isinstance(entry["default"], expected), f"Invalid default in {opcode}")
    return definition, locales


def stage_sources(directory, target, driver, rf24=None):
    target.mkdir(parents=True, exist_ok=True)
    for source in (directory / "src").iterdir():
        shutil.copyfile(source, target / source.name)
    if directory.name == "lora":
        # Builder uploads these as sketch-local files, with no global LoRa dependency.
        header = target / "IndustrialLoRa.h"
        header.write_text(header.read_text().replace("<LoRa.h>", '"IndustrialLoRaDriver.h"'))
        shutil.copyfile(driver / "src/LoRa.h", target / "IndustrialLoRaDriver.h")
        source = (driver / "src/LoRa.cpp").read_text()
        (target / "IndustrialLoRaDriver.cpp").write_text(source.replace("<LoRa.h>", '"IndustrialLoRaDriver.h"'))

    if directory.name == "nrf24":
        require(rf24 is not None, "A pinned RF24 source directory is required")
        names = {name: f"IndustrialNrf24_{name}" for name in RF24_FILES}
        wrapper = target / "IndustrialNrf24.h"
        wrapper.write_text(wrapper.read_text().replace("<RF24.h>", f'"{names["RF24.h"]}"'))
        for filename in RF24_FILES:
            source = (rf24 / filename).read_text(encoding="utf-8")
            for upstream, staged in names.items():
                source = source.replace(f'#include "{upstream}"', f'#include "{staged}"')
            # These conditional headers belong to platforms outside the Uno target.
            source = re.sub(r'#include "(utility/[^"]+)"', r'#include <\1>', source)
            (target / names[filename]).write_text(source, encoding="utf-8")


def worksheet(definition, locales):
    category = definition["category"]
    lines = [
        f"# {locales['en']['name']} / {locales['it']['name']}", "",
        f"- Extension ID: `{definition['id']}`",
        f"- Version: `{definition['version']}`",
        f"- Template: {definition['template']}",
        f"- Device: {definition['device']}",
        f"- Platform: {definition['platform']}",
        f"- Language and mode: {definition['language']}, {definition['mode']}",
        f"- Category: {locales['en']['category']} (`{category['id']}`), color `{category['color']}`",
        f"- Category icon: `{category['icon']}`", "",
        "In each block use the same Upload include field below. Leave declare, setup, _loop and Live code empty.",
        "", f'```text\n{definition["header"]}\n```', "",
    ]
    for block in definition["blocks"]:
        opcode = block["id"]
        lines += [f"## {opcode}", "", f"- Shape: {block['type']}",
                  f"- English: `{locales['en']['blocks'][opcode]}`",
                  f"- Italiano: `{locales['it']['blocks'][opcode]}`"]
        for entry in block["inputs"]:
            value = json.dumps(entry["default"], ensure_ascii=False)
            lines.append(f"- Input `{entry['name']}`: {entry['type']}, default `{value}`")
        lines += ["", "```cpp", block["code"], "```", ""]
    return "\n".join(lines)


def render_fixture(definitions, destination):
    includes = [f'#include {definition["header"]}' for definition in definitions]
    body = ["volatile unsigned int numericResult;", "void setup() {}", "void loop() {"]
    for definition in definitions:
        for block in definition["blocks"]:
            values = {entry["name"]: json.dumps(entry["default"]) for entry in block["inputs"]}
            code = PLACEHOLDER.sub(lambda match: values[match[1]], block["code"])
            if block["type"] == "Command":
                body.append(f"    {code}")
            elif block["type"] == "String":
                body.append(f"    numericResult = {code}.length();")
            else:
                body.append(f"    numericResult = static_cast<unsigned int>({code});")
    # Repeat both a command and a nested reporter, and exercise a String expression as input.
    if any(definition["id"] == "industrial_modbus_rtu" for definition in definitions):
        body += ["    industrialModbus.readHolding(2, 0, 4);",
                 "    if (industrialModbus.readSucceeded()) {",
                 "        numericResult = industrialModbus.unsignedValue(2) + industrialModbus.unsignedValue(3);",
                 "    }"]
    if any(definition["id"] == "industrial_lora_p2p" for definition in definitions):
        body += ['    industrialLoRa.send(String("packet ") + String(numericResult));']
    if any(definition["id"] == "industrial_nrf24_p2p" for definition in definitions):
        body += ['    industrialNrf24.send(String("packet ") + String(numericResult));']
    if any(definition["id"] == "industrial_oled_sh1106" for definition in definitions):
        body += ['    industrialOled.text(0, 0, 128, 1, String("Value ") + String(numericResult));']
    body += ["}", ""]
    (destination / f"{destination.name}.ino").write_text("\n".join(includes + [""] + body))


def main():
    mode = sys.argv[1]
    paths = [ROOT / "extensions" / name for name in EXTENSIONS]
    parsed = [read_extension(path) for path in paths]
    if mode == "check":
        print(f"Builder definitions validated ({sum(len(item[0]['blocks']) for item in parsed)} blocks, en/it)")
        return
    target, driver, rf24 = map(Path, sys.argv[2:])
    if mode == "package":
        for path, (definition, locales) in zip(paths, parsed):
            bundle = target / path.name
            stage_sources(path, bundle / "src", driver, rf24)
            for name in ("blocks", "locales", "assets"):
                shutil.copytree(path / name, bundle / name, dirs_exist_ok=True)
            (bundle / "BLOCKS.md").write_text(worksheet(definition, locales), encoding="utf-8")
            shutil.copyfile(ROOT / "LICENSE", bundle / "LICENSE")
            shutil.copyfile(ROOT / "docs/mblock-extension-builder.md", bundle / "BUILDER.md")
            shutil.copytree(ROOT / "docs/prototype", bundle / "prototype", dirs_exist_ok=True)
            if path.name == "lora":
                shutil.copyfile(driver / "LICENSE", bundle / "LICENSE-LoRa")
            if path.name == "nrf24":
                shutil.copyfile(rf24 / "LICENSE", bundle / "LICENSE-RF24")
    elif mode == "fixtures":
        prototype = target / "builder_probe"
        probe_path = ROOT / "docs/prototype"
        probe_definition, _ = read_extension(probe_path)
        stage_sources(probe_path, prototype / "src", driver)
        render_fixture([probe_definition], prototype)
        fixtures = {
            "builder_modbus": (0,), "builder_lora": (1,), "builder_combined": (0, 1),
            "builder_nrf24": (2,), "builder_modbus_nrf24": (0, 2),
            "builder_oled": (3,), "builder_modbus_oled": (0, 3),
        }
        for name, indices in fixtures.items():
            directory = target / name
            for index in indices:
                stage_sources(paths[index], directory / "src", driver, rf24)
            render_fixture([parsed[index][0] for index in indices], directory)
    else:
        raise ValueError(f"Unknown mode {mode}")


if __name__ == "__main__":
    main()
