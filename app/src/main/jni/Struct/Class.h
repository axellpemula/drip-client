#pragma once
// ---------------------------------------------------------------------------
// Struct/Class.h - Drip Client :: Shadow Hunter: Lost World
//
// Only the *minimum* native wrappers the hooks need. Every offset below is the
// one printed by the dumper, so it is relative to the Il2CppObject pointer
// (klass @0x00, monitor @0x08, first field @0x10).
//
// Nothing here is guessed: each struct/offset carries the dump line it came
// from. Run `tools/mine.sh gen` to re-verify against dump/dump_il2cpp.cs.
// ---------------------------------------------------------------------------

#include <cstdint>
#include <cstddef>
#include <cstring>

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

    constexpr size_t ENABLE_DAMAGE_OVERRIDING   = 0x1C; // 155079
    constexpr size_t DAMAGE_OVERRIDING_VALUE    = 0x20; // 155081
    constexpr size_t ENABLE_HP_OVERRIDING       = 0x30; // 155088
    constexpr size_t HP_OVERRIDING_VALUE        = 0x34; // 155089
    constexpr size_t ACTIVE_SKILL_FREE_CAST     = 0x48; // 155096
    constexpr size_t BYPASS_SKILL_RARITY        = 0x8D; // 155108
    constexpr size_t OPEN_ALL_MAP               = 0x8E; // 155109
    constexpr size_t ENABLE_TIME_OFFSET         = 0xA8; // 155118
    constexpr size_t OFFSET_DAYS                = 0xAC; // 155119
    constexpr size_t OFFSET_HOURS               = 0xB0; // 155120
    constexpr size_t ENABLE_MONSTER_INSTANT_DEATH = 0xD8; // 155130
    constexpr size_t BLOCK_INPUT_MONSTER        = 0x12A; // 155160
    constexpr size_t TURN_OFF_TAKE_DMG          = 0x14C; // 155172
    constexpr size_t VIEW_ID                    = 0x14D; // 155173
    constexpr size_t ENABLE_EXP_OVERRIDING      = 0x49;  // 155091
    constexpr size_t EXP_OVERRIDING_VALUE       = 0x4C;  // 155092
    constexpr size_t BYPASS_CHECK_RANDOM_SEED   = 0xD6;  // 155128
    constexpr size_t OVERRIDE_SHOP_CARD_LEGENDARY_RATE = 0x132; // 155164
    constexpr size_t SHOP_CARD_LEGENDARY_RATE   = 0x134; // 155165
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
