#!/usr/bin/env python3
"""
tools/gen_offsets.py - regenerate app/src/main/jni/Struct/Offsets.gen.h

Every field offset the mod touches is written here, with the dump line it was
read from. The header is the ONLY place a field offset literal is allowed to
exist; feature code reads offsets through Struct/Offsets.h (DripOff::Field),
which prefers the live offset il2cpp reports at runtime and only falls back to
these numbers.

Usage:
    tools/gen_offsets.py            rewrite Struct/Offsets.gen.h
    tools/gen_offsets.py --check    fail if the checked-in file is stale
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DUMP = os.path.join(ROOT, "dump", "dump_il2cpp.cs")
OUT = os.path.join(ROOT, "app", "src", "main", "jni", "Struct", "Offsets.gen.h")

# (namespace, class) -> dumped fields, in dump order
WANTED = [
    ("SH.CB.HT", "CheatTool"),
    ("SH.Combat.Stats", "Stats"),
    ("SH.CO.U", "ScriptableObjectData"),
]

CLASS_RE = re.compile(r"^public (?:class|struct) ([A-Za-z0-9_`.<>]+)")
FIELD_RE = re.compile(r"^\t[^\t/]*?\b([A-Za-z_][A-Za-z0-9_]*);\s*//\s*0x([0-9A-Fa-f]+)")


def kind_of(type_text):
    t = type_text.strip()
    if t.endswith("bool") or t.endswith("Boolean"):
        return "b"
    if t.endswith("int") or t.endswith("Int32") or t.endswith("uint") or t.endswith("UInt32"):
        return "i"
    if t.endswith("float") or t.endswith("Single") or t.endswith("double"):
        return "f"
    # enums dump as their own type name (StatsType, Mode_, ...) and are stored
    # as 4-byte ints, so they behave like an int for the runtime sanity check.
    if t.endswith("Type") or t.endswith("Mode_") or t.endswith("Mode"):
        return "i"
    return "o"


def parse():
    """-> {(ns, cls): {"line": int, "fields": [(name, offset, kind, line)]}}"""
    found = {}
    namespace = ""
    current = None
    with open(DUMP, "r", encoding="utf-8", errors="replace") as fh:
        for lineno, raw in enumerate(fh, 1):
            line = raw.rstrip("\n")
            if line.startswith("// Namespace: "):
                namespace = line[len("// Namespace: "):].strip()
                current = None
                continue
            m = CLASS_RE.match(line)
            if m:
                cls = m.group(1).split("<")[0]
                key = (namespace, cls)
                current = key if key in [(n, c) for n, c in WANTED] else None
                if current is not None:
                    found.setdefault(current, {"line": lineno, "fields": []})
                continue
            if line == "}":
                current = None
                continue
            if current is None:
                continue
            fm = FIELD_RE.match(line)
            if fm:
                name, off = fm.group(1), int(fm.group(2), 16)
                decl = line.split(";")[0]
                tname = decl.strip().split()[-2] if len(decl.strip().split()) > 1 else ""
                found[current]["fields"].append((name, off, kind_of(tname), lineno))
    return found


def render(found):
    out = []
    out.append("// ---------------------------------------------------------------------------")
    out.append("// Struct/Offsets.gen.h - GENERATED FILE, do not edit by hand.")
    out.append("//")
    out.append("// Every field offset the mod uses, read straight out of")
    out.append("// dump/dump_il2cpp.cs. The offsets are relative to the Il2CppObject")
    out.append("// pointer (klass @0x00, monitor @0x08, first field @0x10).")
    out.append("//")
    out.append("// Regenerate : tools/mine.sh offsets")
    out.append("// Drift check: tools/mine.sh offsets --check   (CI runs this)")
    out.append("//")
    out.append("// Feature code never uses these numbers directly: Struct/Offsets.h wraps")
    out.append("// each one in a DripOff::Field, which resolves the *live* offset from")
    out.append("// il2cpp metadata at runtime and only falls back to the value below.")
    out.append("// ---------------------------------------------------------------------------")
    out.append("#pragma once")
    out.append("")
    out.append("#include <cstddef>")
    out.append("")
    out.append("namespace DripOffGen {")
    out.append("")
    total = 0
    for ns, cls in WANTED:
        entry = found.get((ns, cls))
        if entry is None:
            out.append("// %s.%s: NOT FOUND IN DUMP" % (ns, cls))
            out.append("")
            continue
        out.append("// %s.%s  (dump/dump_il2cpp.cs:%d, %d fields)"
                   % (ns, cls, entry["line"], len(entry["fields"])))
        out.append("namespace %s {" % cls)
        for name, off, kind, lineno in entry["fields"]:
            out.append("    constexpr size_t %-34s = 0x%02X;  // dump:%-7d %s"
                       % (name, off, lineno, kind))
            # the dumped type as a real constant: Struct/Class.h static_asserts
            # every accessor against it, so an int/float mix-up cannot compile
            out.append("    constexpr char   %-34s = '%s';" % (name + "_kind", kind))
            total += 1
        out.append("}")
        out.append("")
    out.append("}  // namespace DripOffGen")
    out.append("")
    out.append("// %d dumped fields above get compiled in; the ones the menu reads are" % total)
    out.append("// registered with DripOff::Field in Struct/Class.h.")
    out.append("")
    return "\n".join(out), total


def main():
    check = "--check" in sys.argv[1:]
    found = parse()
    text, total = render(found)
    missing = [("%s.%s" % (n, c)) for n, c in WANTED if (n, c) not in found]
    if missing:
        print("[offsets] dump is missing: %s" % ", ".join(missing))
        if check:
            return 1

    old = None
    if os.path.exists(OUT):
        with open(OUT, "r", encoding="utf-8") as fh:
            old = fh.read()

    if check:
        if old != text:
            print("[offsets] %s is STALE - run tools/mine.sh offsets" % os.path.relpath(OUT, ROOT))
            return 1
        print("[offsets] OK  %s matches the dump (%d fields)"
              % (os.path.relpath(OUT, ROOT), total))
        return 0

    with open(OUT, "w", encoding="utf-8") as fh:
        fh.write(text)
    print("[offsets] wrote %s (%d fields from %d classes)"
          % (os.path.relpath(OUT, ROOT), total, len(WANTED)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
