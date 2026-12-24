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

    // One DripOff::Field per CheatTool member the mod writes. The last number
    // in each initialiser is the generated dump offset; the value actually used
    // is Field::value(), which prefers the offset il2cpp reports at runtime.
    static DripOff::Field ENABLE_DAMAGE_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableDamageOverriding",
            DripOffGen::CheatTool::enableDamageOverriding, DripOff::KIND_BOOL};
    static DripOff::Field DAMAGE_OVERRIDING_VALUE{
            kImage, kCheatNs, kCheatCls, "damageOverridingValue",
            DripOffGen::CheatTool::damageOverridingValue, DripOff::KIND_INT};
    static DripOff::Field ENABLE_HP_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableHPOverriding",
            DripOffGen::CheatTool::enableHPOverriding, DripOff::KIND_BOOL};
    static DripOff::Field HP_OVERRIDING_VALUE{
            kImage, kCheatNs, kCheatCls, "hpOverridingValue",
            DripOffGen::CheatTool::hpOverridingValue, DripOff::KIND_INT};
    static DripOff::Field ACTIVE_SKILL_FREE_CAST{
            kImage, kCheatNs, kCheatCls, "activeSkillFreeCast",
            DripOffGen::CheatTool::activeSkillFreeCast, DripOff::KIND_BOOL};
    static DripOff::Field BYPASS_SKILL_RARITY{
            kImage, kCheatNs, kCheatCls, "bypassSkillRarity",
            DripOffGen::CheatTool::bypassSkillRarity, DripOff::KIND_BOOL};
    static DripOff::Field OPEN_ALL_MAP{
            kImage, kCheatNs, kCheatCls, "openAllMap",
            DripOffGen::CheatTool::openAllMap, DripOff::KIND_BOOL};
    static DripOff::Field ENABLE_TIME_OFFSET{
            kImage, kCheatNs, kCheatCls, "enableTimeOffset",
            DripOffGen::CheatTool::enableTimeOffset, DripOff::KIND_BOOL};
    static DripOff::Field OFFSET_DAYS{
            kImage, kCheatNs, kCheatCls, "offsetDays",
            DripOffGen::CheatTool::offsetDays, DripOff::KIND_INT};
    static DripOff::Field OFFSET_HOURS{
            kImage, kCheatNs, kCheatCls, "offsetHours",
            DripOffGen::CheatTool::offsetHours, DripOff::KIND_INT};
    static DripOff::Field ENABLE_MONSTER_INSTANT_DEATH{
            kImage, kCheatNs, kCheatCls, "enableMonsterInstantDeath",
            DripOffGen::CheatTool::enableMonsterInstantDeath, DripOff::KIND_BOOL};
    static DripOff::Field BLOCK_INPUT_MONSTER{
            kImage, kCheatNs, kCheatCls, "blockInputMonster",
            DripOffGen::CheatTool::blockInputMonster, DripOff::KIND_BOOL};
    static DripOff::Field TURN_OFF_TAKE_DMG{
            kImage, kCheatNs, kCheatCls, "turnOffTakeDmg",
            DripOffGen::CheatTool::turnOffTakeDmg, DripOff::KIND_BOOL};
    static DripOff::Field VIEW_ID{
            kImage, kCheatNs, kCheatCls, "viewID",
            DripOffGen::CheatTool::viewID, DripOff::KIND_BOOL};
    static DripOff::Field ENABLE_EXP_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableExpOverriding",
            DripOffGen::CheatTool::enableExpOverriding, DripOff::KIND_BOOL};
    static DripOff::Field EXP_OVERRIDING_VALUE{
            kImage, kCheatNs, kCheatCls, "expOverridingValue",
            DripOffGen::CheatTool::expOverridingValue, DripOff::KIND_INT};
    static DripOff::Field BYPASS_CHECK_RANDOM_SEED{
            kImage, kCheatNs, kCheatCls, "bypassCheckRandomSeed",
            DripOffGen::CheatTool::bypassCheckRandomSeed, DripOff::KIND_BOOL};
    static DripOff::Field OVERRIDE_SHOP_CARD_LEGENDARY_RATE{
            kImage, kCheatNs, kCheatCls, "overrideShopCardLegendaryRate",
            DripOffGen::CheatTool::overrideShopCardLegendaryRate, DripOff::KIND_BOOL};
    static DripOff::Field SHOP_CARD_LEGENDARY_RATE{
            kImage, kCheatNs, kCheatCls, "shopCardLegendaryRate",
            DripOffGen::CheatTool::shopCardLegendaryRate, DripOff::KIND_FLOAT};

    // Fields the menu never writes but that the runtime check still reads, so a
    // shifted CheatTool layout is reported instead of silently mistyped.
    static DripOff::Field CRIT_CHANCE_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "critChanceOverriding",
            DripOffGen::CheatTool::critChanceOverriding, DripOff::KIND_BOOL};
    static DripOff::Field ENABLE_GOLD_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableGoldOverriding",
            DripOffGen::CheatTool::enableGoldOverriding, DripOff::KIND_BOOL};
    static DripOff::Field ENABLE_DROP_RATE_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableDropRateOverriding",
            DripOffGen::CheatTool::enableDropRateOverriding, DripOff::KIND_BOOL};
    static DripOff::Field ENABLE_WEIGHT_OVERRIDING{
            kImage, kCheatNs, kCheatCls, "enableWeightOverriding",
            DripOffGen::CheatTool::enableWeightOverriding, DripOff::KIND_BOOL};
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
    static DripOff::Field TYPE{
            DripCheat::kImage, "SH.Combat.Stats", "Stats", "type",
            DripOffGen::Stats::type, DripOff::KIND_INT};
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
