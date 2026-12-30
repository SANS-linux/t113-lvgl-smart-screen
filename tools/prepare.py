"""Create a separate Linux CMake source tree using an existing T113 SDK."""
from pathlib import Path
import argparse
import shutil

ROOT = Path(__file__).resolve().parents[1]
SDK_DIRS = [
    "platform", "lvgl", "component/font", "component/hal", "component/net",
    "component/osal", "component/player", "component/usb_hid", "component/wifi",
    "component/bt_audio/include", "component/bt_audio/lib",
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sdk", type=Path, help="app_sdk directory with platform/t113")
    parser.add_argument("output", type=Path, help="new directory, outside this repo and the SDK")
    args = parser.parse_args()
    sdk = args.sdk.expanduser().resolve()
    out = args.output.expanduser().resolve()
    if args.output.is_symlink() or out.exists() or sdk in out.parents or ROOT in out.parents:
        parser.error("Choose a new directory outside this repo and the SDK.")
    missing = [d for d in SDK_DIRS if not (sdk / d).is_dir()]
    if missing:
        parser.error("Missing SDK directories: " + ", ".join(missing))
    out.mkdir(parents=True)
    shutil.copy2(str(ROOT / "CMakeLists.txt"), str(out))
    for folder in ("app_demo2", "component/bt_audio"):
        for src in (ROOT / folder).rglob("*"):
            if not src.is_file() or (src.suffix not in (".c", ".h") and src.name != "CMakeLists.txt"):
                continue
            dst = out / src.relative_to(ROOT)
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(str(src), str(dst))
    for folder in SDK_DIRS:
        (out / folder).symlink_to(sdk / folder, target_is_directory=True)
    resources = (ROOT / "docs/resources.txt").read_text(encoding="utf-8").splitlines()
    absent = []
    for asset in resources:
        rel = Path("app_demo2/res") / asset
        if rel.is_absolute() or ".." in rel.parts:
            parser.error("Invalid resource path")
        if not (sdk / rel).is_file():
            absent.append(asset)
            continue
        shutil.copy2(str(sdk / rel), str(out / rel))
    print("Prepared", out)
    print("Resources found: {}/{}".format(len(resources) - len(absent), len(resources)))
    for path in absent:
        print("Supply this asset before running on the board:", path)


if __name__ == "__main__":
    main()
