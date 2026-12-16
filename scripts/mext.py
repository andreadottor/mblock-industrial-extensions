"""Build and validate desktop MEXT candidates from the project definitions."""
import argparse
import json
import re
import sys
import tempfile
from pathlib import Path
from zipfile import BadZipFile, ZipFile, ZipInfo

from builder import EXTENSIONS, LABEL_ARGUMENT, ROOT, read_extension, require, stage_sources

RUNTIME = Path(__file__).with_name("mext-runtime.js")
IDENTIFIER = r"[a-z][a-z0-9_]*"
PLATFORM = ["mblockpc"]
TARGET = "arduino_uno"


def encode_json(value):
    return json.dumps(value, ensure_ascii=True, indent=2, allow_nan=False) + "\n"


def make_members(directory, driver, rf24=None):
    definition, locales = read_extension(directory)
    extension_id = definition["id"]
    category = definition["category"]
    version = definition["version"]
    require(re.fullmatch(IDENTIFIER, extension_id), "Invalid MEXT extension ID")
    require(re.fullmatch(IDENTIFIER, category["id"]), "Invalid MEXT category ID")
    require(re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version), "Invalid MEXT version")
    require(re.fullmatch(r"#[a-fA-F0-9]{6}", category["color"]), "Invalid MEXT category color")
    require(
        [definition[key] for key in ("device", "platform", "language", "mode")]
        == ["Arduino Uno", "mBlock PC", "ArduinoC", "Upload"],
        "Unsupported MEXT target, platform, language or mode",
    )

    with tempfile.TemporaryDirectory() as temp:
        target = Path(temp)
        stage_sources(directory, target, driver, rf24)
        sources = {}
        for path in sorted(target.iterdir()):
            require(re.fullmatch(r"[A-Za-z][A-Za-z0-9_]*\.(h|cpp)", path.name),
                    f"Unexpected Arduino source filename: {path.name}")
            sources[f"src/{path.name}"] = path.read_bytes().decode("utf-8")
    header = json.loads(definition["header"])
    require(header in sources and header.endswith(".h"), "Arduino include points to a missing header")
    for filename, code in sources.items():
        for include in re.findall(r'^\s*#\s*include\s+"([^"]+)"', code, re.MULTILINE):
            require(f"src/{include}" in sources, f"{filename} references missing {include}")

    blocks = []
    for block in definition["blocks"]:
        arguments = {}
        for entry in block["inputs"]:
            require(entry["type"] in ("Number", "String") and type(entry["default"]) is not bool,
                    f"Invalid argument in {block['id']}")
            arguments[entry["name"]] = {
                "type": entry["type"].lower(),
                "defaultValue": entry["default"],
            }
        blocks.append({
            "opcode": block["id"],
            "blockType": block["type"].lower(),
            "checkboxInFlyout": False,
            "hidden": False,
            "gap": 12,
            "arguments": arguments,
            "branchCount": 0,
            "platform": PLATFORM,
            "codes": {"arduinoc": {"code": block["code"], "sections": {"include": [definition["header"]]}}},
        })

    names = {language: locale["name"] for language, locale in locales.items()}
    descriptions = {language: locale.get("description", locale["name"]) for language, locale in locales.items()}
    translations = {}
    reserved_keys = {extension_id, "extensionName", "extensionDescription", category["id"]}
    for language, locale in locales.items():
        labels = {opcode: LABEL_ARGUMENT.sub(r" [\1]", label) for opcode, label in locale["blocks"].items()}
        require(reserved_keys.isdisjoint(labels), "Opcode collides with a translation key")
        translations[language] = {
            extension_id: names[language],
            "extensionName": names[language],
            "extensionDescription": descriptions[language],
            category["id"]: locale["category"],
            **labels,
        }

    icon_file = "imgs/category.svg"
    cover_file = "res/category.svg"
    icon = (directory / category["icon"]).read_bytes()
    manifest = {
        "id": extension_id,
        "iconURL": f"{extension_id}/{icon_file}",
        "coverURL": f"./{cover_file}",
        "name": names,
        "description": descriptions,
        "targets": [TARGET],
        "main": f"{extension_id}/index.js",
        "codeTypes": ["arduinoc"],
        "device": False,
        "sortId": 999,
        "version": version,
        "extApiVersion": ["1.0.1"],
        "platform": PLATFORM,
        "feature": [],
    }
    upload = {"middlewares": [{
        "name": "arduino",
        "params": {"sources": [{"filename": name, "code": code} for name, code in sources.items()]},
    }]}
    info = {
        "id": extension_id,
        "targets": [{"name": TARGET, "options": {"upload": upload}}],
        "codeTypes": manifest["codeTypes"],
        "version": version,
        "platform": PLATFORM,
        "categories": [{
            "name": category["id"],
            "colors": [category["color"]] * 3,
            "menuIconURI": "",
            "blockIcon": {"type": "image", "width": 28, "height": 26, "src": manifest["iconURL"]},
            "blocks": blocks,
            "menus": {},
        }],
        # The target already provides the sketch template and the Uno event hat.
        "generators": [],
        "translationMap": translations,
        "snippets": {},
        "generatorStartBlocks": [],
        "feature": [],
        "mustLoginBlocks": [],
        "disabledOffline": [],
        "disabledOnline": [f"{extension_id}.{block['opcode']}" for block in blocks],
    }
    runtime = RUNTIME.read_text(encoding="utf-8").replace("/* MEXT_PAYLOAD */", encode_json(info).rstrip(), 1)
    members = {
        "manifest.json": encode_json(manifest).encode(),
        "index.js": runtime.encode(),
        icon_file: icon,
        cover_file: icon,
        "LICENSE": (ROOT / "LICENSE").read_bytes(),
        **{f"i18n/{language}.json": encode_json(messages).encode()
           for language, messages in translations.items()},
        **{name: code.encode() for name, code in sources.items()},
    }
    if directory.name == "lora":
        members["LICENSE-LoRa"] = (driver / "LICENSE").read_bytes()
    if directory.name == "nrf24":
        members["LICENSE-RF24"] = (rf24 / "LICENSE").read_bytes()
    return members


def validate(archive_path, expected):
    with ZipFile(archive_path) as archive:
        require(sorted(archive.namelist()) == sorted(expected), "Missing, duplicate or unexpected MEXT members")
        require(archive.testzip() is None, "Invalid MEXT ZIP CRC")
        for name, content in expected.items():
            require(archive.read(name) == content, f"MEXT content differs from the inputs: {name}")


def write_mext(archive_path, members):
    with tempfile.TemporaryDirectory(dir=archive_path.parent) as temp:
        candidate = Path(temp) / archive_path.name
        with ZipFile(candidate, "w") as archive:
            for name in sorted(members):
                # writestr with an explicit ZipInfo uses a fixed 1980 timestamp and ZIP_STORED.
                archive.writestr(ZipInfo(name), members[name])
        validate(candidate, members)
        candidate.replace(archive_path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("build", "check", "probe"))
    parser.add_argument("output", type=Path)
    parser.add_argument("driver", type=Path, nargs="?")
    parser.add_argument("rf24", type=Path, nargs="?")
    args = parser.parse_args()
    if args.mode != "probe" and (args.driver is None or args.rf24 is None):
        parser.error("build and check require the staged LoRa and RF24 driver directories")
    projects = {"industrial-probe": ROOT / "docs/prototype"} if args.mode == "probe" else {
        name: ROOT / "extensions" / name for name in EXTENSIONS
    }

    try:
        packages = {name: make_members(project, args.driver, args.rf24) for name, project in projects.items()}
        ids = [json.loads(members["manifest.json"])["id"] for members in packages.values()]
        require(len(ids) == len(set(ids)), "Duplicate MEXT extension IDs")
        if args.mode != "check":
            args.output.mkdir(parents=True, exist_ok=True)
        for name, members in packages.items():
            path = args.output / f"{name}.mext"
            if args.mode == "check":
                validate(path, members)
            else:
                write_mext(path, members)
            print(f"Structurally validated {path}")
    except (OSError, ValueError, KeyError, TypeError, BadZipFile, RuntimeError) as error:
        print(f"MEXT packaging failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
