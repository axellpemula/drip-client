#!/usr/bin/env python3
"""Patch an apktool-decoded AndroidManifest.xml so that the native payload
(lib/arm64-v8a/libanogs.so) is loaded before any game code runs.

The module has no Java sources, so the loader has to be a smali class that the
manifest points at. This helper only touches the <application> tag:

  * android:name            -> com.drip.client.Loader
  * android:extractNativeLibs -> true

Usage:
    python3 tools/inject_manifest.py <manifest> --app-name   # print original name
    python3 tools/inject_manifest.py <manifest> --apply      # rewrite the tag
"""
import argparse
import re
import sys

LOADER = "com.drip.client.Loader"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--app-name", action="store_true",
                    help="print the original android:name of <application> (empty if none)")
    ap.add_argument("--apply", action="store_true", help="rewrite the tag")
    args = ap.parse_args()

    text = open(args.manifest, encoding="utf-8").read()
    match = re.search(r"<application\b[^>]*>", text, re.S)
    if not match:
        print("error: no <application> element in the manifest", file=sys.stderr)
        return 2

    tag = match.group(0)
    name = re.search(r'android:name="([^"]*)"', tag)

    if args.app_name:
        print(name.group(1) if name else "")
        return 0

    if not args.apply:
        print("error: use --app-name or --apply", file=sys.stderr)
        return 2

    new_tag = tag
    if name:
        new_tag = re.sub(r'android:name="[^"]*"', 'android:name="%s"' % LOADER, new_tag, count=1)
    else:
        new_tag = new_tag.replace("<application", '<application android:name="%s"' % LOADER, 1)

    if re.search(r'android:extractNativeLibs="[^"]*"', new_tag):
        new_tag = re.sub(r'android:extractNativeLibs="[^"]*"',
                         'android:extractNativeLibs="true"', new_tag, count=1)
    else:
        new_tag = new_tag.replace("<application", '<application android:extractNativeLibs="true"', 1)

    open(args.manifest, "w", encoding="utf-8").write(text.replace(tag, new_tag, 1))
    print(new_tag)
    return 0


if __name__ == "__main__":
    sys.exit(main())
