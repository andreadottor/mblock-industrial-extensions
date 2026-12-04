"""Validate project definitions and prepare Extension Builder inputs.

The compiled fixtures substitute the documented placeholders locally. Makeblock
owns the actual transcoder and .mext export.
"""
import json
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXTENSIONS = ("modbus-rtu", "lora")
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


def stage_sources(directory, target, driver):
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
    body += ["}", ""]
    (destination / f"{destination.name}.ino").write_text("\n".join(includes + [""] + body))


def main():
    mode = sys.argv[1]
    paths = [ROOT / "extensions" / name for name in EXTENSIONS]
    parsed = [read_extension(path) for path in paths]
    if mode == "check":
        print(f"Builder definitions validated ({sum(len(item[0]['blocks']) for item in parsed)} blocks, en/it)")
        return
    target, driver = map(Path, sys.argv[2:])
    if mode == "package":
        for path, (definition, locales) in zip(paths, parsed):
            bundle = target / path.name
            stage_sources(path, bundle / "src", driver)
            for name in ("blocks", "locales", "assets"):
                shutil.copytree(path / name, bundle / name, dirs_exist_ok=True)
            (bundle / "BLOCKS.md").write_text(worksheet(definition, locales), encoding="utf-8")
            shutil.copyfile(ROOT / "LICENSE", bundle / "LICENSE")
            shutil.copyfile(ROOT / "docs/mblock-extension-builder.md", bundle / "BUILDER.md")
            shutil.copytree(ROOT / "docs/prototype", bundle / "prototype", dirs_exist_ok=True)
            if path.name == "lora":
                shutil.copyfile(driver / "LICENSE", bundle / "LICENSE-LoRa")
    elif mode == "fixtures":
        prototype = target / "builder_probe"
        (prototype / "src").mkdir(parents=True, exist_ok=True)
        for filename, destination in (("IndustrialProbe.h", "src/IndustrialProbe.h"),
                                      ("probe.ino.txt", "builder_probe.ino")):
            shutil.copyfile(ROOT / "docs/prototype" / filename, prototype / destination)
        for name, indices in (("builder_modbus", (0,)), ("builder_lora", (1,)), ("builder_combined", (0, 1))):
            directory = target / name
            for index in indices:
                stage_sources(paths[index], directory / "src", driver)
            render_fixture([parsed[index][0] for index in indices], directory)
    else:
        raise ValueError(f"Unknown mode {mode}")


if __name__ == "__main__":
    main()
