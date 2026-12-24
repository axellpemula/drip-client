#!/usr/bin/env python3
"""
tools/sigcheck.py - compare every hook prototype in Hook.h with the dump

Why this exists: a hook whose C++ prototype does not match the dumped
signature is silently wrong. `float F()` vs `int F()` is not "just a cast" -
the float comes back in `s0`, the int in `x0`, so the game reads garbage and
the feature simply does not work (or the toggle-off path corrupts the call).
The same applies to instance vs static methods: an instance method needs the
implicit `this` argument first.

The check is intentionally strict about *return types of primitives* (that is
where the ABI breaks) and about the parameter count. Parameter types are only
compared when both sides are primitives; enums and structs are passed as
`int`/`void *`, which cannot be told apart from the dump alone and is safe on
arm64.

Usage:
    tools/sigcheck.py            report + exit 1 on a mismatch
    tools/sigcheck.py --quiet    only print mismatches
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOOK_H = os.path.join(ROOT, "app", "src", "main", "jni", "Hook.h")
DUMP = os.path.join(ROOT, "dump", "dump_il2cpp.cs")

# dump primitive -> acceptable C++ spellings
PRIM = {
    "bool": {"bool"},
    "int": {"int", "int32_t", "int32", "unsigned", "uint32_t"},
    "uint": {"uint32_t", "int", "int32_t", "unsigned"},
    "long": {"int64_t", "long", "int64"},
    "ulong": {"uint64_t", "unsigned long", "int64_t"},
    "short": {"int16_t", "short", "int"},
    "byte": {"uint8_t", "unsigned char", "int"},
    "sbyte": {"int8_t", "char", "int"},
    "float": {"float"},
    "double": {"double", "float"},
    "void": {"void"},
}

# struct returns that are deliberately re-declared in Struct/Class.h
STRUCT_RET = {
    "Touch": {"DripTouch"},
    "ProtectedInt": {"DripProtectedInt"},
}


def const_map():
    """DripOffsets::TIME_NS -> "UnityEngine" ... from Struct/Class.h"""
    path = os.path.join(ROOT, "app", "src", "main", "jni", "Struct", "Class.h")
    src = open(path, encoding="utf-8", errors="replace").read()
    out = {}
    for m in re.finditer(r"constexpr\s+const\s+char\s*\*\s*(\w+)\s*=\s*\"([^\"]*)\"", src):
        out[m.group(1)] = m.group(2)
    return out


def parse_hooks():
    """-> list of dict(name, ret, args, ns, cls, method, params)"""
    src = open(HOOK_H, encoding="utf-8", errors="replace").read()

    protos = {}
    for m in re.finditer(r"static\s+([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*(orig_\w+)\s*\)\s*\(([^;]*?)\)\s*=",
                         src):
        protos[m.group(2)[5:]] = {"ret": m.group(1).strip(), "args": m.group(3).strip()}

    hooks = {}
    for m in re.finditer(r"static\s+([A-Za-z_][\w \t\*]*?)\s+(hook_\w+)\s*\(([^)]*)\)\s*\{", src):
        hooks[m.group(2)[5:]] = {"ret": m.group(1).strip(), "args": m.group(3).strip()}

    calls = []
    for m in re.finditer(r"DripHookMethod\(\s*([^;]*?)\)\s*;", src, re.S):
        parts = [p.strip() for p in m.group(1).split(",")]
        if len(parts) < 5:
            continue
        consts = const_map()
        def val(tok):
            tok = tok.strip()
            if tok.startswith('"'):
                return tok.strip('"')
            if "::" in tok:
                return consts.get(tok.split("::")[-1], tok)
            return tok
        cls = val(parts[2])
        method = val(parts[3])
        ns = val(parts[1])
        try:
            pc = int(parts[4])
        except ValueError:
            continue
        fn = re.search(r"(?:hook_)(\w+)", parts[5]) if len(parts) > 5 else None
        calls.append({"ns": ns, "cls": cls, "method": method, "params": pc,
                      "fn": fn.group(1) if fn else None})

    for c in calls:
        c["proto"] = hooks.get(c["fn"]) or protos.get(c["fn"])
    return calls


def parse_dump_index():
    """class/method/paramcount -> list of (line, ret, params_list, is_static)"""
    idx = {}
    namespace = ""
    current = None
    with open(DUMP, encoding="utf-8", errors="replace") as fh:
        for lineno, raw in enumerate(fh, 1):
            line = raw.rstrip("\n")
            if line.startswith("// Namespace: "):
                namespace = line[len("// Namespace: "):].strip()
                current = None
                continue
            m = re.match(r"^public (?:sealed |abstract |static )*(class|struct|enum)\s+([\w`.<>]+)", line)
            if m:
                current = m.group(2).split("<")[0]
                continue
            if current is None:
                continue
            sig = re.match(r"^\t(public|private|protected|internal)(.*?)\(([^)]*)\)\s*\{\s*\}", line)
            if not sig:
                continue

            # "	public static float GetLevel" -> name = GetLevel, ret = float
            head = line.split("(")[0]
            mods = {"public", "private", "protected", "internal", "static", "virtual",
                    "override", "sealed", "readonly", "async", "extern", "unsafe", "new"}
            toks = [t for t in head.replace("\t", " ").split() if t not in mods]
            if len(toks) < 2:
                continue
            name = toks[-1]
            ret = " ".join(toks[:-1])

            params = sig.group(3).strip()
            plist = []
            if params:
                depth = 0
                cur = ""
                for ch in params:
                    if ch in "<([":
                        depth += 1
                    elif ch in ">)]":
                        depth -= 1
                    if ch == "," and depth == 0:
                        plist.append(cur.strip())
                        cur = ""
                    else:
                        cur += ch
                if cur.strip():
                    plist.append(cur.strip())

            key = (current, name, len(plist))
            idx.setdefault(key, []).append((lineno, ret, plist, "static" in head))
    return idx


def norm_type(t):
    t = t.replace("const", " ").replace("*", " ").replace("&", " ")
    return re.sub(r"\s+", " ", t).strip()


def main():
    quiet = "--quiet" in sys.argv[1:]
    calls = parse_hooks()
    idx = parse_dump_index()

    errors = []
    checked = 0
    for c in calls:
        if not c["proto"]:
            errors.append("%s::%s - no prototype found in Hook.h for hook_%s"
                          % (c["cls"], c["method"], c["fn"]))
            continue
        hits = idx.get((c["cls"], c["method"], c["params"]))
        if not hits:
            errors.append("%s::%s/%d - NOT found in the dump" % (c["cls"], c["method"], c["params"]))
            continue
        line, dret, dparams, static = hits[0]
        checked += 1

        cret = c["proto"]["ret"]
        cargs = [a for a in c["proto"]["args"].split(",") if a.strip()]
        cparams = [a for a in cargs[0 if static else 1:]]

        # return type
        base = dret.split(".")[-1]
        if base in PRIM:
            allowed = PRIM[base]
            got = norm_type(cret)
            if got not in allowed and not any(got.endswith(" " + a) or got == a for a in allowed):
                errors.append("%s::%s - return type: dump says %s, Hook.h says %s"
                              % (c["cls"], c["method"], base, cret))
        elif base in STRUCT_RET:
            got = norm_type(cret)
            if got not in STRUCT_RET[base]:
                errors.append("%s::%s - return struct: dump says %s, Hook.h says %s"
                              % (c["cls"], c["method"], base, cret))
        elif base not in PRIM:
            pass  # class/object return: pointer-shaped either way, not checked

        # parameter count (implicit `this` is not in the dump signature)
        if len(cparams) != len(dparams):
            errors.append("%s::%s - param count: dump has %d, Hook.h has %d"
                          % (c["cls"], c["method"], len(dparams), len(cparams)))

        # primitive parameter types only
        for i, (cp, dp) in enumerate(zip(cparams, dparams)):
            dpt = dp.split()[-1] if " " in dp else dp
            dpt = dpt.split(".")[-1]
            if dpt not in PRIM:
                continue
            got = norm_type(cp)
            if got not in PRIM[dpt] and got not in ("void",):
                errors.append("%s::%s - param %d: dump says %s, Hook.h says %s"
                              % (c["cls"], c["method"], i + 1, dpt, cp))

    if not quiet:
        print("[sigcheck] %d hooks compared against %s" % (checked, os.path.relpath(DUMP, ROOT)))
    if errors:
        print("[sigcheck] %d PROBLEM(S):" % len(errors))
        for e in errors:
            print("  - " + e)
        return 1
    print("[sigcheck] OK - every hook prototype matches the dumped signature")
    return 0


if __name__ == "__main__":
    sys.exit(main())
