// Exercise only the locally generated runtime through the observed UMD API.
const assert = require("node:assert/strict");
const vm = require("node:vm");
const fs = require("node:fs");
const code = fs.readFileSync(process.argv[2], "utf8");
const window = {
    MbApi: {
        getExtResPath(path, extensionId) {
            assert.ok(path.startsWith(extensionId + "/imgs/"));
            return path;
        }
    }
};

const commonJS = { window, exports: {} };
vm.runInNewContext(code, commonJS);
const browser = { window };
vm.runInNewContext(code, browser);
const amd = { window, exports: {} };
amd.define = (dependencies, factory) => {
    assert.equal(JSON.stringify(dependencies), '["exports"]');
    factory(amd.exports);
};
amd.define.amd = true;
vm.runInNewContext(code, amd);

const extension = new commonJS.exports.default();
const info = extension.getInfo();
for (const exports of [browser.unknown, amd.exports]) {
    assert.equal(JSON.stringify(new exports.default().getInfo()), JSON.stringify(info));
}

const events = [];
const app = {
    workspace: {
        enableBlocks: (...ids) => events.push(["enable", ids]),
        disableBlocks: (...ids) => events.push(["disable", ids])
    }
};
const handler = extension.getHandler();
handler.onLoad(app, { isUploadMode: () => false });
assert.equal(handler.afterChangeUploadMode(app), true);
assert.equal(handler.afterChangeDebugMode(app), true);
process.stdout.write(JSON.stringify([info, events]));
