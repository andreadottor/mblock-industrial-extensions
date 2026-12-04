(function (root, factory) {
    if (typeof define === "function" && define.amd) {
        define(["exports"], factory);
    } else if (typeof exports !== "undefined") {
        factory(exports);
    } else {
        root.unknown = {};
        factory(root.unknown);
    }
}(this, function (exports) {
    "use strict";
    const data = /* MEXT_PAYLOAD */;

    function setMode(app, upload) {
        if (upload) {
            app.workspace.enableBlocks(...data.disabledOnline);
        } else {
            app.workspace.disableBlocks(...data.disabledOnline);
        }
    }

    class IndustrialExtension {
        getInfo() {
            const info = JSON.parse(JSON.stringify(data));
            const icon = info.categories[0].blockIcon;
            icon.src = window.MbApi.getExtResPath(icon.src, info.id);
            return info;
        }

        getHandler() {
            return {
                onLoad(app, target) {
                    if (target && typeof target.isUploadMode === "function") {
                        setMode(app, target.isUploadMode());
                    }
                },
                onSelect(app, target) {
                    setMode(app, target.isUploadMode());
                },
                afterChangeUploadMode(app) {
                    setMode(app, true);
                    return true;
                },
                afterChangeDebugMode(app) {
                    setMode(app, false);
                    return true;
                }
            };
        }
    }

    Object.defineProperty(exports, "__esModule", { value: true });
    exports.default = IndustrialExtension;
}));
