#pragma once
// ---------------------------------------------------------------------------
// Struct/Offsets.h - the offset-update mechanism (hard rule)
//
// HARD RULE: no feature code reads a field through a raw literal. Every field
// offset goes through DripOff::Field:
//
//   1. dump offset   - generated into Offsets.gen.h by `tools/mine.sh offsets`
//                      and drift-checked in CI (`tools/mine.sh offsets --check`)
//   2. live offset   - DripOff::UpdateAll() asks il2cpp for the field offset at
//                      runtime (Il2CppGetFieldOffset -> il2cpp_field_get_offset)
//                      and *updates* the field when the game build shifted
//   3. read path     - Field::value() returns the live offset when it resolved,
//                      otherwise the dumped one; there is no other way to get a
//                      number out of this header
//
// Fields register themselves, so UpdateAll() covers everything that is
// actually compiled in - adding a field in Struct/Class.h is enough, there is
// no second list to keep in sync.
// ---------------------------------------------------------------------------

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "Offsets.gen.h"

namespace DripOff {

constexpr int kMaxFields = 256;

enum FieldKind : char {
    KIND_BOOL   = 'b',   // 1 byte, must be 0/1
    KIND_INT    = 'i',   // 4 bytes
    KIND_FLOAT  = 'f',   // 4 bytes
    KIND_OBJECT = 'o',   // pointer, not sanity-checked
};

struct Field;

// registry (one translation unit: Main.cpp) --------------------------------
Field *g_Fields[kMaxFields] = {};
int    g_FieldCount = 0;
int    g_UpdatedByIl2Cpp = 0;   // live offsets that came back from il2cpp
int    g_DriftedOffsets  = 0;   // live != dump (game build shifted)
int    g_FailedFieldChecks = 0; // byte sanity check failed

struct Field {
    const char *image;       // assembly, e.g. "Assembly-CSharp.dll"
    const char *ns;          // namespace of the declaring class
    const char *cls;         // class name
    const char *name;        // field name (exactly as dumped)
    size_t      dumpOffset;  // from Offsets.gen.h
    FieldKind   kind;
    size_t      liveOffset;  // 0 = not resolved (fall back to the dump)
    bool        driftLogged;

    Field(const char *image_, const char *ns_, const char *cls_, const char *name_,
          size_t dumpOffset_, FieldKind kind_)
            : image(image_), ns(ns_), cls(cls_), name(name_), dumpOffset(dumpOffset_),
              kind(kind_), liveOffset(0), driftLogged(false) {
        if (g_FieldCount < kMaxFields) g_Fields[g_FieldCount++] = this;
    }

    // THE read path. Never use dumpOffset directly outside this header.
    inline size_t value() const { return liveOffset ? liveOffset : dumpOffset; }
    inline operator size_t() const { return value(); }
    inline bool resolvedLive() const { return liveOffset != 0; }
};

// byte sanity check for a bool flag (0/1). A wrong offset almost never lands
// on a 0/1 byte, so this catches a shifted layout before it writes garbage.
inline bool ByteLooksLikeBool(const void *obj, size_t off) {
    uint8_t b = 0;
    memcpy(&b, reinterpret_cast<const uint8_t *>(obj) + off, sizeof(b));
    return b == 0 || b == 1;
}

// ---------------------------------------------------------------------------
// DRIP_FIELD - the only way a field is declared in Struct/Class.h
//
// It carries four things at once: the dump offset (generated), the class/field
// names il2cpp needs to update it at runtime, the accessor kind, and a
// static_assert that the accessor kind EQUALS the type the dump printed for
// that field. So `float` field read as `int` (or a bool read as an int) is a
// compile error, not a silently dead feature.
//
//   kind 'b' -> 1 byte bool      (KIND_BOOL)
//   kind 'i' -> 4 byte int/enum  (KIND_INT)
//   kind 'f' -> 4 byte float     (KIND_FLOAT)
//   kind 'o' -> object reference (KIND_OBJECT, never read as a number)
// ---------------------------------------------------------------------------
#define DRIP_FIELD(VAR, IMG, NS, CLSSTR, GEN, NAME, KIND)                        \
    static DripOff::Field VAR{IMG, NS, CLSSTR, #NAME, DripOffGen::GEN::NAME,     \
                              DripOff::KIND_##KIND};                             \
    static_assert(DripOffGen::GEN::NAME##_kind == DripOff::KIND_##KIND,          \
                  "dump type mismatch: " #GEN "::" #NAME);

}  // namespace DripOff
