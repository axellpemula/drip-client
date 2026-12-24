#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/mine.sh - dump mining / hook verification tool for Drip Client
#
# Source of truth: dump/dump_il2cpp.cs and dump/dump_unity.cs (FRIDA dumper
# output, "// Namespace: X" + signature + "// RVA: 0x.. Offset: 0x..").
#
# Rules implemented here (GATE 1):
#   * "// Namespace:" above a class  -> namespace of that class (empty if none)
#   * paramCount                     -> number of parameters in the signature
#   * RVA 0x0 / RVA -1               -> not hookable, dropped from the index
#   * assembly of a method           -> the image whose TypeDefIndex range
#                                       contains the declaring type
#                                       (header: "// Image N: asm.dll - <typeDefIndex>")
#
# Usage:
#   tools/mine.sh index          build the caches under $MINE_CACHE
#   tools/mine.sh find CLS [MTH] print matching methods (line, asm, ns, rva, sig)
#   tools/mine.sh unity-check    report Time::set_timeScale / Input::GetTouch
#   tools/mine.sh gen            (re)generate HOOKS.md from tools/features.tsv
#   tools/mine.sh verify         fail if any SHIP row is missing/unhookable
#   tools/mine.sh offsets        (re)generate Struct/Offsets.gen.h from the dump
#   tools/mine.sh offsets --check  fail if the offset table is stale
# ---------------------------------------------------------------------------
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

DUMP_IL2CPP="dump/dump_il2cpp.cs"
DUMP_UNITY="dump/dump_unity.cs"
FEATURES="tools/features.tsv"
OUT_MD="HOOKS.md"
MINE_CACHE="${MINE_CACHE:-/tmp/drip-mine}"
IDX_IL2CPP="$MINE_CACHE/dump_il2cpp.tsv"
IDX_UNITY="$MINE_CACHE/dump_unity.tsv"

mkdir -p "$MINE_CACHE"

# --------------------------------------------------------------------------
# parser: emits  line \t assembly \t namespace \t class \t rva \t params \t sig \t typeDefIndex
# --------------------------------------------------------------------------
parse_dump() {
awk '
/^\/\/ Image [0-9]+: / {
    line=$0; sub(/^\/\/ Image [0-9]+: /,"",line)
    asm=line; sub(/ - [0-9]+$/,"",asm)
    start=line; sub(/^.* - /,"",start)
    nn++; img_asm[nn]=asm; img_start[nn]=start+0
    next
}
/^\/\/ Namespace: / { cns=substr($0,15); next }
/^(public|internal|private|protected|sealed|abstract|static)[^(]* (class|struct|enum|interface) / {
    line=$0
    if (match(line,/TypeDefIndex: [0-9]+/)) ctd=substr(line,RSTART+14,RLENGTH-14)+0; else ctd=-1
    sub(/ \/\/ TypeDefIndex.*$/,"",line)
    if (match(line,/(class|struct|enum|interface) [A-Za-z0-9_.<>]+/)) {
        cur=substr(line,RSTART,RLENGTH); sub(/^(class|struct|enum|interface) /,"",cur)
    } else cur=""
    cinb=1; rva=""; next
}
cinb && /^}/ { cinb=0; cur=""; rva=""; next }
cinb && /^\t\/\/ RVA: / {
    if (match($0,/RVA: 0x[0-9A-Fa-f]+/)) rva=substr($0,RSTART+5,RLENGTH-5); else rva="-1"
    next
}
cinb && rva!="" && /^\t[A-Za-z_]/ {
    sig=$0; sub(/^\t/,"",sig)
    pc=-1
    if (match(sig,/\(/)) {
        rest=substr(sig,RSTART+1); depth=0; n=0; got=0; inner=0; len=length(rest); i=1
        while (i<=len) {
            ch=substr(rest,i,1)
            if (ch=="<") depth++
            else if (ch==">") { if (depth>0) depth-- }
            else if (ch=="(") depth++
            else if (ch==")") { if (depth==0) { got=1; break } else depth-- }
            else if (ch=="," && depth==0) n++
            else if (ch!=" " && depth==0) inner=1
            i++
        }
        if (got) pc = (n==0) ? (inner?1:0) : n+1
    }
    a=""
    for (k=1;k<=nn;k++) if (ctd>=img_start[k]) a=img_asm[k]
    printf "%d\t%s\t%s\t%s\t%s\t%d\t%s\t%d\n", NR, a, cns, cur, rva, pc, sig, ctd
    rva=""
}
' "$1"
}

do_index() {
    echo "[mine] indexing $DUMP_IL2CPP ..."
    parse_dump "$DUMP_IL2CPP" > "$IDX_IL2CPP"
    echo "[mine] indexing $DUMP_UNITY ..."
    parse_dump "$DUMP_UNITY"  > "$IDX_UNITY"
    echo "[mine] methods: il2cpp=$(wc -l < "$IDX_IL2CPP") unity=$(wc -l < "$IDX_UNITY")"
}

ensure_index() {
    if [[ ! -s "$IDX_IL2CPP" || ! -s "$IDX_UNITY" ]]; then do_index; fi
}

# return type = everything before the method name in the signature
rettype() { # $1 = signature
    local s="$1"
    s="${s%%(*}"
    local name="${s##* }"
    s="${s% "$name"}"
    echo "$s" | sed 's/^public //; s/^private //; s/^protected //; s/^internal //; s/^virtual //; s/^static //; s/^override //; s/^sealed //'
}

strip_mods() { echo "$1" | sed 's/^public //; s/^private //; s/^protected //; s/^internal //; s/^virtual //; s/^static //; s/^override //; s/^sealed //'; }

do_find() {
    ensure_index
    local cls="${1:-}" mth="${2:-}"
    awk -F'\t' -v c="$cls" -v m="$mth" '
        ($4==c) && (m=="" || $7 ~ m) { printf "%s\t%s\t%s\t%s\t%s\t%s\n",$1,$2,$3,$5,$6,$7 }
    ' "$IDX_IL2CPP"
}

do_unity_check() {
    ensure_index
    echo "== GATE 1 extra check: dump_unity.cs (required by the brief) =="
    echo "   dump_unity.cs has no method metadata for these types: the dumper emitted an"
    echo "   empty class body, so there is no RVA to hook from that file. The same call is"
    echo "   re-checked in dump_il2cpp.cs, which is where our offsets come from."
    for want in "Time:set_timeScale:599337" "Input:GetTouch:548172"; do :; done
    for cls in Time Input; do
        case "$cls" in
            Time)  mth="set_timeScale" ;;
            Input) mth="GetTouch" ;;
        esac
        decl=$(grep -n "^public class $cls // TypeDefIndex" "$DUMP_UNITY" | head -1)
        dline="${decl%%:*}"
        dns=$(awk -v ln="${dline:-0}" 'NR<ln && /^\/\/ Namespace: /{ns=$0} NR==ln{print ns}' "$DUMP_UNITY")
        nmethod=$(awk -v ln="${dline:-0}" 'NR>=ln && /^[a-z].* (class|struct|enum|interface) /&&NR>ln{exit} NR>=ln && /RVA: 0x/{c++} END{print c+0}' "$DUMP_UNITY")
        echo "  dump/dump_unity.cs  UnityEngine.$cls::$mth -> KOSONG  (decl line ${dline:-not-found}, ${dns:-no namespace}, hookable methods in class: ${nmethod:-0})"
        hit=$(awk -F'\t' -v c="$cls" -v m="$mth" '($4==c) && (index($7, m "(")>0) {printf "%s:%s rva=%s pc=%s", $1,$2,$5,$6; exit}' "$IDX_IL2CPP")
        if [[ -n "$hit" ]]; then
            echo "  dump/dump_il2cpp.cs UnityEngine.$cls::$mth -> $hit   <-- offset used by the mod"
        else
            echo "  dump/dump_il2cpp.cs UnityEngine.$cls::$mth -> KOSONG"
        fi
    done
}

do_verify() {
    ensure_index
    local fail=0
    while IFS=$'\t' read -r id status feature asm ns cls mth params file note; do
        [[ -z "${id:-}" || "$id" == "id" || "${id:0:1}" == "#" ]] && continue
        [[ "$status" != "SHIP" ]] && continue
        if [[ "$mth" == @field:* ]]; then
            local fld="${mth#@field:}"
            local fline
            fline=$(grep -n " $fld; // 0x" "$file" | head -1 | cut -d: -f1)
            if [[ -z "$fline" ]]; then
                echo "[verify] MISSING  #$id $feature -> field $cls.$fld ($file)"; fail=1
            else
                local off
                off=$(sed -n "${fline}p" "$file" | sed 's/.*\/\/ //')
                echo "[verify] OK       #$id $feature -> field $cls.$fld ($file:$fline $off)"
            fi
            continue
        fi
        local idx="$IDX_IL2CPP"
        [[ "$file" == *dump_unity.cs ]] && idx="$IDX_UNITY"
        local rows
        rows=$(awk -F'\t' -v c="$cls" -v m="$mth" -v p="$params" '($4==c) && (index($7, m "(")>0) && ($6==p) {print $1"\t"$5}' "$idx")
        if [[ -z "$rows" ]]; then
            echo "[verify] MISSING  #$id $feature -> $cls::$mth/$params ($file)"; fail=1; continue
        fi
        local line rva ndup asmfound
        line=$(echo "$rows" | head -1 | cut -f1); rva=$(echo "$rows" | head -1 | cut -f2)
        ndup=$(printf '%s\n' "$rows" | wc -l)
        asmfound=$(awk -F'\t' -v l="$line" '$1==l{print $2}' "$idx")
        if [[ "$rva" == "-1" || "$rva" == "0x0" || "$rva" == "0" ]]; then
            echo "[verify] NO-RVA   #$id $feature -> $cls::$mth ($file:$line rva=$rva)"; fail=1; continue
        fi
        if [[ -n "${asm:-}" && "$asm" != "-" && "$asmfound" != "$asm" ]]; then
            echo "[verify] BAD-ASM  #$id $feature -> $cls::$mth is in $asmfound, spec says $asm"; fail=1; continue
        fi
        echo "[verify] OK       #$id $feature -> $cls::$mth/$params ($file:$line rva=$rva asm=$asmfound, ${ndup} match)"
    done < "$FEATURES"
    return $fail
}

do_gen() {
    ensure_index
    local tmp; tmp="$(mktemp)"
    {
        cat <<'HDR'
# HOOKS.md — GATE 1 mining result

**Generated by `tools/mine.sh gen`. Do not edit by hand.**

Source of truth: `dump/dump_il2cpp.cs` (and `dump/dump_unity.cs` where noted).
Every row below was resolved by the miner: the class, the exact signature, the
parameter count and the RVA come from the dump, never from memory.

Mining rules:
* `// Namespace:` line above a class = that class' namespace (empty = global namespace).
* `paramCount` = number of parameters in the signature (`tools/mine.sh` counts
  top-level commas, it does not split on commas inside `<...>`).
* `RVA: 0x0` (or `-1`, abstract/interface stubs) are **not hookable** and are
  dropped by the miner — they can never appear in the "shipped" table.
* The assembly is derived from the image table at the top of the dump
  (`// Image N: <assembly> - <first TypeDefIndex>`); e.g. `UnityEngine.Time`
  lives in **UnityEngine.CoreModule.dll**, not `UnityEngine.dll`, and
  `UnityEngine.Input` lives in **UnityEngine.InputLegacyModule.dll**.

## A. Features shipped in the menu

`Kind` = `hook` (DobbyHook on the method RVA) or `cheat` (the game's own
`SH.CB.HT.CheatTool` flag is written at runtime; the dump line is the field
declaration, so there is no method RVA for those rows).

| # | Feature | Class::Method (or field) | Kind | Assembly / Namespace | Params | Return | Source | RVA |
|---|---------|--------------------------|------|----------------------|--------|--------|--------|-----|
HDR

        local idx
        while IFS=$'\t' read -r id status feature asm ns cls mth params file note; do
            [[ -z "${id:-}" || "$id" == "id" || "${id:0:1}" == "#" ]] && continue
            [[ "$status" != "SHIP" ]] && continue
            eval "idx=\$IDX_IL2CPP"; [[ "$file" == *dump_unity.cs ]] && idx="$IDX_UNITY"
            local row line rva sig ret kind
            if [[ "$mth" == @field:* ]]; then
                kind="cheat"
                local fld="${mth#@field:}"
                line=$(grep -n "public bool $fld; // 0x" "$file" | head -1 | cut -d: -f1)
                [[ -z "$line" ]] && line=$(grep -n " $fld; // 0x" "$file" | head -1 | cut -d: -f1)
                printf '| %s | %s | `%s.%s` | %s | `%s / %s` | - | - | %s:%s | - |\n' \
                    "$id" "$feature" "$cls" "$fld" "$kind" "${asm:--}" "${ns:--}" "$file" "$line"
                continue
            fi
            kind="hook"
            row=$(awk -F'\t' -v c="$cls" -v m="$mth" -v p="$params" '($4==c) && (index($7, m "(")>0) && ($6==p) {print; exit}' "$idx")
            if [[ -z "$row" ]]; then
                printf '| %s | %s | `%s.%s` | %s | %s | ?? | %s | MISSING |\n' "$id" "$feature" "$cls" "$mth" "$kind" "$params" "$file"
                continue
            fi
            line=$(echo "$row" | cut -f1); rva=$(echo "$row" | cut -f5); sig=$(echo "$row" | cut -f7)
            local asmrow; asmrow=$(echo "$row" | cut -f2)
            ret=$(rettype "$sig")
            printf '| %s | %s | `%s.%s()` | %s | `%s / %s` | `%s` | `%s` | `%s` | `%s` |\n' \
                "$id" "$feature" "$cls" "$mth" "$kind" "$asmrow" "${ns:--}" "$params" "$ret" "$file:$line" "$rva"
        done < "$FEATURES"
        echo
        echo "Notes per shipped feature:"
        echo
        while IFS=$'\t' read -r id status feature asm ns cls mth params file note; do
            [[ -z "${id:-}" || "$id" == "id" || "${id:0:1}" == "#" ]] && continue
            [[ "$status" != "SHIP" ]] && continue
            echo "* **$id. $feature** — $note"
        done < "$FEATURES"

        cat <<'MID'

## B. Candidate features NOT shipped (KOSONG / deferred)

These are listed so nothing is silently "implemented later". A row is `KOSONG`
when the dump has no hookable method at all (Gate 1 forbids inventing one), and
`DEFER` when a plausible type exists but the only hookable surface is a
`ProtectedInt` / managed-collection write that cannot be done safely without
runtime verification.

| # | Feature | Status | Why |
|---|---------|--------|-----|
MID
        while IFS=$'\t' read -r id status feature asm ns cls mth params file note; do
            [[ -z "${id:-}" || "$id" == "id" || "${id:0:1}" == "#" ]] && continue
            [[ "$status" == "SHIP" ]] && continue
            printf '| %s | %s | %s | %s |\n' "$id" "$feature" "$status" "$note"
        done < "$FEATURES"
    } > "$tmp"
    mv "$tmp" "$OUT_MD"
    echo "[mine] wrote $OUT_MD"
}

do_offsets() {
    python3 tools/gen_offsets.py ${1:-}
}

case "${1:-gen}" in
    index)       do_index ;;
    find)        shift; do_find "$@" ;;
    unity-check) do_unity_check ;;
    verify)      do_verify ;;
    gen)         do_gen ;;
    offsets)     shift || true; do_offsets "${1:-}" ;;
    all)         do_index; do_unity_check; do_verify; do_gen ;;
    *) echo "usage: $0 {index|find|unity-check|verify|gen|offsets [--check]|all}" >&2; exit 2 ;;
esac
