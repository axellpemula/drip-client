#pragma once
// ---------------------------------------------------------------------------
// Struct/Class.h - Drip Client :: Shadow Hunter: Lost World
//
// Only the *minimum* native wrappers the hooks need. Every offset below is the
// one printed by the dumper, so it is relative to the Il2CppObject pointer
// (klass @0x00, monitor @0x08, first field @0x10).
//
// Nothing here is guessed: every field offset comes from Struct/Offsets.gen.h,
// which is generated from dump/dump_il2cpp.cs (`tools/mine.sh offsets`) and
// drift-checked in CI. Nothing in this file is a raw offset literal any more:
// each field is a DripOff::Field, so the value can be *updated* from il2cpp
// metadata at runtime (see Struct/Offsets.h).
// ---------------------------------------------------------------------------

#include <cstdint>
#include <cstddef>
#include <cstring>

#include "Offsets.h"

extern bool g_IsGameReady;

// ---------------------------------------------------------------------------
// Raw field access helpers (an Il2CppObject pointer + the dumped offset)
// ---------------------------------------------------------------------------
template <typename T>
static inline T *DripFieldPtr(void *obj, size_t off) {
    return reinterpret_cast<T *>(reinterpret_cast<uint8_t *>(obj) + off);
}

template <typename T>
static inline T DripFieldGet(void *obj, size_t off) {
    return *DripFieldPtr<T>(obj, off);
}

template <typename T>
static inline void DripFieldSet(void *obj, size_t off, T value) {
    *DripFieldPtr<T>(obj, off) = value;
}

// ---------------------------------------------------------------------------
// UnityEngine.Touch  (dump/dump_il2cpp.cs:710745, struct size 0x44)
// Field order/offsets are copied verbatim from the dump; the menu needs
// m_Position and m_Phase only, the rest is there so the return ABI matches
// (the hook returns the struct by value, so the layout has to be exact).
// ---------------------------------------------------------------------------
struct DripVector2 {
    float X;
    float Y;
};

enum DripTouchPhase : int32_t {
    DRIP_TOUCH_BEGAN     = 0,
    DRIP_TOUCH_MOVED     = 1,
    DRIP_TOUCH_STATIONARY = 2,
    DRIP_TOUCH_ENDED     = 3,
    DRIP_TOUCH_CANCELED  = 4,
};

struct DripTouch {
    int32_t      m_FingerId;               // 0x00
    DripVector2  m_Position;               // 0x04
    DripVector2  m_RawPosition;            // 0x0C
    DripVector2  m_PositionDelta;          // 0x14
    float        m_TimeDelta;              // 0x1C
    int32_t      m_TapCount;               // 0x20
    int32_t      m_Phase;                  // 0x24 TouchPhase
    int32_t      m_Type;                   // 0x28 TouchType
    float        m_Pressure;               // 0x2C
    float        m_maximumPossiblePressure;// 0x30
    float        m_Radius;                 // 0x34
    float        m_RadiusVariance;         // 0x38
    float        m_AltitudeAngle;          // 0x3C
    float        m_AzimuthAngle;           // 0x40
};

// The hook returns the struct by value, so a layout drift is a hard crash:
// let the compiler prove the numbers above instead of trusting the comment.
static_assert(sizeof(DripVector2) == 0x08, "UnityEngine.Vector2 is 8 bytes");
static_assert(sizeof(DripTouch) == 0x44, "UnityEngine.Touch is 0x44 bytes");
static_assert(offsetof(DripTouch, m_Position) == 0x04, "Touch.m_Position @0x04");
static_assert(offsetof(DripTouch, m_Phase) == 0x24, "Touch.m_Phase @0x24");

// ---------------------------------------------------------------------------
// SH.Combat.Stats.Stats  (dump/dump_il2cpp.cs:164532)
// Only the StatsType tag is needed: the get_BakedFloatValue hook uses it to
// decide which stat the caller is asking about.
// ---------------------------------------------------------------------------
struct DripStats {
    void   *klass;    // 0x00
    void   *monitor;  // 0x08
    int32_t type;     // 0x10  StatsType
};

// SH.Combat.Stats.StatsType values used by the mod (dump/dump_il2cpp.cs:164700)
enum DripStatsType : int32_t {
    DRIP_STAT_RAW_ATK             = 1,
    DRIP_STAT_CRIT_DMG_SCALE      = 2,
    DRIP_STAT_SKILL_SCALE         = 6,
    DRIP_STAT_FIRE_RAW_ATK        = 16,
    DRIP_STAT_LIGHTNING_RAW_ATK   = 19,
    DRIP_STAT_POISON_RAW_ATK      = 22,
    DRIP_STAT_ICE_RAW_ATK         = 25,
    DRIP_STAT_CD_REDUCTION_SCALE  = 26,
    DRIP_STAT_ATK_SPEED           = 27,
    DRIP_STAT_NORMAL_ATK_UP_SCALE = 34,
    DRIP_STAT_CAST_SPEED          = 35,
};

// ---------------------------------------------------------------------------
// SH.CB.HT.CheatTool  (dump/dump_il2cpp.cs:155072)
// This is the game's OWN in-house cheat object (a ScriptableObject that the
// build already contains, together with its 100+ tuning flags). Instead of
// re-implementing damage formulas we flip the flags the game itself reads.
// The instance is reachable through the static field
//   SH.CO.U.ScriptableObjectData.HackTool   (dump/dump_il2cpp.cs:151946, 0x60)
// ---------------------------------------------------------------------------
namespace DripCheat {
    constexpr const char *kImage      = "Assembly-CSharp.dll";
    constexpr const char *kHolderNs   = "SH.CO.U";
    constexpr const char *kHolderCls  = "ScriptableObjectData";
    constexpr const char *kHolderFld  = "HackTool";
    constexpr const char *kCheatNs    = "SH.CB.HT";
    constexpr const char *kCheatCls   = "CheatTool";

    // One DRIP_FIELD per CheatTool member the mod writes. The macro pulls the
    // offset from Struct/Offsets.gen.h, registers the field for the runtime
    // offset update, and static_asserts the accessor kind against the type the
    // dump printed (so a float field read as int cannot compile).
    DRIP_FIELD(ENABLE_DAMAGE_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableDamageOverriding, BOOL)
    DRIP_FIELD(DAMAGE_OVERRIDING_VALUE, kImage, kCheatNs, kCheatCls, CheatTool, damageOverridingValue, INT)
    DRIP_FIELD(ENABLE_HP_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableHPOverriding, BOOL)
    DRIP_FIELD(HP_OVERRIDING_VALUE, kImage, kCheatNs, kCheatCls, CheatTool, hpOverridingValue, INT)
    DRIP_FIELD(ACTIVE_SKILL_FREE_CAST, kImage, kCheatNs, kCheatCls, CheatTool, activeSkillFreeCast, BOOL)
    DRIP_FIELD(BYPASS_SKILL_RARITY, kImage, kCheatNs, kCheatCls, CheatTool, bypassSkillRarity, BOOL)
    DRIP_FIELD(OPEN_ALL_MAP, kImage, kCheatNs, kCheatCls, CheatTool, openAllMap, BOOL)
    DRIP_FIELD(ENABLE_TIME_OFFSET, kImage, kCheatNs, kCheatCls, CheatTool, enableTimeOffset, BOOL)
    DRIP_FIELD(OFFSET_DAYS, kImage, kCheatNs, kCheatCls, CheatTool, offsetDays, INT)
    DRIP_FIELD(OFFSET_HOURS, kImage, kCheatNs, kCheatCls, CheatTool, offsetHours, INT)
    DRIP_FIELD(ENABLE_MONSTER_INSTANT_DEATH, kImage, kCheatNs, kCheatCls, CheatTool, enableMonsterInstantDeath, BOOL)
    DRIP_FIELD(BLOCK_INPUT_MONSTER, kImage, kCheatNs, kCheatCls, CheatTool, blockInputMonster, BOOL)
    DRIP_FIELD(TURN_OFF_TAKE_DMG, kImage, kCheatNs, kCheatCls, CheatTool, turnOffTakeDmg, BOOL)
    DRIP_FIELD(VIEW_ID, kImage, kCheatNs, kCheatCls, CheatTool, viewID, BOOL)
    DRIP_FIELD(ENABLE_EXP_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableExpOverriding, BOOL)
    DRIP_FIELD(EXP_OVERRIDING_VALUE, kImage, kCheatNs, kCheatCls, CheatTool, expOverridingValue, INT)
    DRIP_FIELD(BYPASS_CHECK_RANDOM_SEED, kImage, kCheatNs, kCheatCls, CheatTool, bypassCheckRandomSeed, BOOL)
    DRIP_FIELD(OVERRIDE_SHOP_CARD_LEGENDARY_RATE, kImage, kCheatNs, kCheatCls, CheatTool, overrideShopCardLegendaryRate, BOOL)
    DRIP_FIELD(SHOP_CARD_LEGENDARY_RATE, kImage, kCheatNs, kCheatCls, CheatTool, shopCardLegendaryRate, FLOAT)

    // Fields the menu never writes but that the runtime check still reads, so a
    // shifted CheatTool layout is reported instead of silently mistyped.
    DRIP_FIELD(CRIT_CHANCE_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, critChanceOverriding, BOOL)
    DRIP_FIELD(ENABLE_GOLD_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableGoldOverriding, BOOL)
    DRIP_FIELD(ENABLE_DROP_RATE_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableDropRateOverriding, BOOL)
    DRIP_FIELD(ENABLE_WEIGHT_OVERRIDING, kImage, kCheatNs, kCheatCls, CheatTool, enableWeightOverriding, BOOL)
}

// ---------------------------------------------------------------------------
// EntrySystem.ProtectedInt (dump/dump_il2cpp.cs:102892, 8 bytes)
//
// The game keeps a few currencies (gacha / fortune-box tickets, ancient-opal
// price) inside this string-backed struct: `public string v; // 0x0`, plus
// `static ProtectedInt Parse(int/long)` and `static int op_Implicit(...)`.
//
// A hook that returns one of these is NOT "allocating a managed object from
// native code": we call the game's own ProtectedInt.Parse(value) and hand its
// result straight back, so the runtime owns and tracks the string. The struct
// is only passed through - no field inside it is read or written, so there is
// no offset to route here (the 8-byte layout is all we need, and the
// static_assert proves it).
// ---------------------------------------------------------------------------
struct DripProtectedInt {
    void *v;   // EntrySystem.ProtectedInt.v - managed string, runtime owned
};
static_assert(sizeof(DripProtectedInt) == 0x08, "EntrySystem.ProtectedInt is 8 bytes");

namespace DripProtected {
    constexpr const char *kImage = DripCheat::kImage;   // Assembly-CSharp.dll
    constexpr const char *kNs    = "EntrySystem";
    constexpr const char *kCls   = "ProtectedInt";

    // Resolved by *name* at bootstrap (DripProtectedResolve), never by RVA:
    // `Parse` is overloaded (int/long), both produce the same struct and both
    // have one parameter, so either resolution is fine.
    typedef DripProtectedInt (*ParseFn)(long);
    static ParseFn parse = nullptr;

    inline bool ready() { return parse != nullptr; }
    inline DripProtectedInt make(long value) { return parse(value); }
    inline DripProtectedInt zero() { return DripProtectedInt{nullptr}; }
}

// SH.Combat.Stats.Stats::type - read by the get_BakedFloatValue hook to know
// which stat the game is asking for.
namespace DripStatsFields {
    DRIP_FIELD(TYPE, DripCheat::kImage, "SH.Combat.Stats", "Stats", Stats, type, INT)
}

// ---------------------------------------------------------------------------
// Verified il2cpp offsets used by the mod (all re-printed by tools/mine.sh)
// ---------------------------------------------------------------------------
namespace DripOffsets {
    // UnityEngine.Time.set_timeScale(float) - dump/dump_il2cpp.cs:599391
    constexpr const char *TIME_IMAGE   = "UnityEngine.CoreModule.dll";
    constexpr const char *TIME_NS      = "UnityEngine";
    constexpr const char *TIME_CLASS   = "Time";

    // UnityEngine.Input.GetTouch(int) - dump/dump_il2cpp.cs:710941
    constexpr const char *INPUT_IMAGE  = "UnityEngine.InputLegacyModule.dll";
    constexpr const char *INPUT_NS     = "UnityEngine";
    constexpr const char *INPUT_CLASS  = "Input";

    constexpr const char *CS_IMAGE     = "Assembly-CSharp.dll";
}
