#pragma once
// ---------------------------------------------------------------------------
// Hook.h - Drip Client :: Shadow Hunter: Lost World (com.eapublishing.dhsw.free)
//
// Every hook below lists the dump origin it was mined from. The rules this
// file follows:
//   * instance hooks check `_this != NULL` before touching anything;
//   * toggle off  -> the original function is called, unchanged;
//   * a method whose il2cpp offset cannot be resolved (offset 0) is NEVER
//     hooked - it is logged as "offset 0: <class>::<method>" and counted;
//   * the return/parameter types match the dump exactly.
//
// Re-verify the whole table with:  tools/mine.sh verify
// ---------------------------------------------------------------------------

extern ProcMap _Libil2cpp;

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:599391  UnityEngine.Time::set_timeScale(float)
// (UnityEngine.CoreModule.dll - UnityEngine)
//
// The value the game asks for is *scaled*, never replaced: pause asks for 0.0
// and 0.0 * factor stays 0.0, so pausing/hit-stop keep working.
// ---------------------------------------------------------------------------
static void (*orig_set_timeScale)(float) = nullptr;

static void hook_set_timeScale(float value) {
    float scale = value;
    if (g_GameSpeed && g_GameSpeedMul > 0.0f) {
        scale = value * g_GameSpeedMul;
        if (scale < 0.0f) scale = 0.0f;
        if (scale > 100.0f) scale = 100.0f;
    }
    if (orig_set_timeScale != nullptr) orig_set_timeScale(scale);
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:710941  UnityEngine.Input::GetTouch(int index)
// (UnityEngine.InputLegacyModule.dll - UnityEngine)  -> returns Touch by value
//
// Infrastructure: ImGui has no input source inside a Unity player, the menu
// reads the finger from here. dump_unity.cs has no metadata for this method
// (see tools/mine.sh unity-check), dump_il2cpp.cs does.
// ---------------------------------------------------------------------------
static DripTouch (*orig_GetTouch)(int) = nullptr;
static volatile int   g_TouchPhase = -1;   // -1 = nothing new this frame
static volatile float g_TouchX = 0.0f;
static volatile float g_TouchY = 0.0f;

static DripTouch hook_GetTouch(int index) {
    DripTouch touch;
    memset(&touch, 0, sizeof(touch));
    if (orig_GetTouch == nullptr) return touch;
    touch = orig_GetTouch(index);
    if (index == 0) {
        g_TouchX = touch.m_Position.X;
        g_TouchY = touch.m_Position.Y;
        g_TouchPhase = touch.m_Phase;
    }
    return touch;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:164601  SH.Combat.Stats.Stats::get_BakedFloatValue()
// (Assembly-CSharp.dll - SH.Combat.Stats)
//
// Feeds both "Attack Speed" and "Stats Scale". The stat kind is read from the
// dumped field Stats.type (offset 0x10, dump/dump_il2cpp.cs:164534) so only the
// requested stats are multiplied. The multiplication is stateless, so calling
// this getter twice cannot accumulate.
// ---------------------------------------------------------------------------
static float (*orig_get_BakedFloatValue)(void *) = nullptr;

static bool DripIsOffensiveStat(int type) {
    switch (type) {
        case DRIP_STAT_RAW_ATK:
        case DRIP_STAT_SKILL_SCALE:
        case DRIP_STAT_CRIT_DMG_SCALE:
        case DRIP_STAT_FIRE_RAW_ATK:
        case DRIP_STAT_LIGHTNING_RAW_ATK:
        case DRIP_STAT_POISON_RAW_ATK:
        case DRIP_STAT_ICE_RAW_ATK:
        case DRIP_STAT_NORMAL_ATK_UP_SCALE:
            return true;
        default:
            return false;
    }
}

static float hook_get_BakedFloatValue(void *_this) {
    if (_this == nullptr) return 0.0f;
    float value = (orig_get_BakedFloatValue != nullptr) ? orig_get_BakedFloatValue(_this) : 0.0f;
    const int type = DripFieldGet<int32_t>(_this, 0x10);
    if (g_StatsScale && DripIsOffensiveStat(type)) value *= g_StatsScaleMul;
    if (g_AttackSpeedUp && (type == DRIP_STAT_ATK_SPEED || type == DRIP_STAT_CAST_SPEED)) value *= g_AttackSpeedMul;
    return value;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:80364  ES.Core.Skills.Cooldowns.TimeCooldown::Remaining()
// dump/dump_il2cpp.cs:80373  ES.Core.Skills.Cooldowns.TimeCooldown::IsComplete()
// (Assembly-CSharp.dll)
//
// Cooldown is a pure timer object; reporting "0 seconds left / complete" is
// what the HUD and the cast check both read.
// ---------------------------------------------------------------------------
static float (*orig_TimeCooldown_Remaining)(void *) = nullptr;
static bool  (*orig_TimeCooldown_IsComplete)(void *) = nullptr;

static float hook_TimeCooldown_Remaining(void *_this) {
    if (_this == nullptr) return 0.0f;
    if (g_SkillNoCooldown) return 0.0f;
    return (orig_TimeCooldown_Remaining != nullptr) ? orig_TimeCooldown_Remaining(_this) : 0.0f;
}

static bool hook_TimeCooldown_IsComplete(void *_this) {
    if (_this == nullptr) return true;
    if (g_SkillNoCooldown) return true;
    return (orig_TimeCooldown_IsComplete != nullptr) ? orig_TimeCooldown_IsComplete(_this) : true;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:101451  EntrySystem.MainCharacterData::GetLevel()
// dump/dump_il2cpp.cs:101442  EntrySystem.MainCharacterData::GetPlayTimeAsMinutes()
// dump/dump_il2cpp.cs:101439  EntrySystem.MainCharacterData::GetPlayTime()
// (Assembly-CSharp.dll - EntrySystem)
//
// Value getters with no side effects: safe to override, and safe to leave
// alone. The save file is re-read on login, so these are session/UI values.
// ---------------------------------------------------------------------------
static float (*orig_GetLevel)(void *) = nullptr;
static int   (*orig_GetPlayTimeAsMinutes)(void *) = nullptr;
static int   (*orig_GetPlayTime)(void *) = nullptr;

static float hook_GetLevel(void *_this) {
    if (_this == nullptr) return 0.0f;
    if (g_LevelMax) return (float) g_LevelMaxValue;
    return (orig_GetLevel != nullptr) ? orig_GetLevel(_this) : 0.0f;
}

static int hook_GetPlayTimeAsMinutes(void *_this) {
    if (_this == nullptr) return 0;
    if (g_SetPlaytime) return g_PlaytimeMinutes;
    return (orig_GetPlayTimeAsMinutes != nullptr) ? orig_GetPlayTimeAsMinutes(_this) : 0;
}

static int hook_GetPlayTime(void *_this) {
    if (_this == nullptr) return 0;
    if (g_SetPlaytime) return g_PlaytimeMinutes * 60;
    return (orig_GetPlayTime != nullptr) ? orig_GetPlayTime(_this) : 0;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:91803  WorldMap.WorldMapData::GetCollectedStars()
// (Assembly-CSharp.dll - WorldMap)
// ---------------------------------------------------------------------------
static int (*orig_GetCollectedStars)(void *) = nullptr;

static int hook_GetCollectedStars(void *_this) {
    if (_this == nullptr) return 0;
    if (g_UnlockAllMaps) return g_StarCount;
    return (orig_GetCollectedStars != nullptr) ? orig_GetCollectedStars(_this) : 0;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:290378  SH.Feature.Costume.CostumeData::IsUnlockedColor(int costumeId, CostumeColor color)
// (Assembly-CSharp.dll - SH.Feature.Costume) - CostumeColor is an enum (int ABI)
// ---------------------------------------------------------------------------
static bool (*orig_IsUnlockedColor)(void *, int, int) = nullptr;

static bool hook_IsUnlockedColor(void *_this, int costumeId, int color) {
    if (_this == nullptr) return false;
    if (g_UnlockAllCostume) return true;
    return (orig_IsUnlockedColor != nullptr) ? orig_IsUnlockedColor(_this, costumeId, color) : false;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:277876  SH.Feature.FU.FeatureUnlockedData::HasUnlocked(FeatureName featureName)
// (Assembly-CSharp.dll - SH.Feature.FU) - FeatureName is an enum (int ABI)
// ---------------------------------------------------------------------------
static bool (*orig_HasUnlocked)(void *, int) = nullptr;

static bool hook_HasUnlocked(void *_this, int featureName) {
    if (_this == nullptr) return false;
    if (g_UnlockAllFeatures) return true;
    return (orig_HasUnlocked != nullptr) ? orig_HasUnlocked(_this, featureName) : false;
}

// ---------------------------------------------------------------------------
// dump/dump_il2cpp.cs:151000  SH.Key.KeyData::CurrentKeyNow()
// dump/dump_il2cpp.cs:150979  SH.Key.KeyData::ConsumeKey(int value)
// dump/dump_il2cpp.cs:150997  SH.Key.KeyData::get_MaxKey()  (called, not hooked)
// (Assembly-CSharp.dll - SH.Key)
// ---------------------------------------------------------------------------
static float (*orig_CurrentKeyNow)(void *) = nullptr;
static void  (*orig_ConsumeKey)(void *, int) = nullptr;
static int   (*orig_get_MaxKey)(void *) = nullptr;

static float hook_CurrentKeyNow(void *_this) {
    if (_this == nullptr) return 0.0f;
    if (g_UnlimitedKeys) {
        if (orig_get_MaxKey != nullptr) return (float) orig_get_MaxKey(_this);
        return 9999.0f;
    }
    return (orig_CurrentKeyNow != nullptr) ? orig_CurrentKeyNow(_this) : 0.0f;
}

static void hook_ConsumeKey(void *_this, int value) {
    if (_this == nullptr) return;
    if (g_UnlimitedKeys) return;            // never spend a key while the toggle is on
    if (orig_ConsumeKey != nullptr) orig_ConsumeKey(_this, value);
}

// ---------------------------------------------------------------------------
// SH.CB.HT.CheatTool bridge  (dump/dump_il2cpp.cs:155072)
//
// The instance lives in the static field SH.CO.U.ScriptableObjectData.HackTool
// (dump/dump_il2cpp.cs:151946). We read it through the il2cpp static-field API,
// snapshot the fields we manage the first time we see the object, and then
// mirror the menu toggles onto it. Toggle off -> the snapshot value is written
// back, so nothing is left "stuck" on.
// ---------------------------------------------------------------------------
struct DripCheatSnapshot {
    bool  valid;
    void *tool;
    bool  enableDamageOverriding;
    int   damageOverridingValue;
    bool  enableHpOverriding;
    int   hpOverridingValue;
    bool  activeSkillFreeCast;
    bool  bypassSkillRarity;
    bool  openAllMap;
    bool  enableTimeOffset;
    int   offsetDays;
    int   offsetHours;
    bool  enableMonsterInstantDeath;
    bool  blockInputMonster;
    bool  turnOffTakeDmg;
    bool  viewID;
};

static DripCheatSnapshot g_CheatSnap = {};

static void *DripGetCheatTool() {
    void *tool = nullptr;
    Il2CppGetStaticFieldValue(DripCheat::kImage, DripCheat::kHolderNs, DripCheat::kHolderCls,
                              DripCheat::kHolderFld, &tool);
    return tool;
}

static void DripCheatCapture(void *tool) {
    g_CheatSnap.tool                       = tool;
    g_CheatSnap.enableDamageOverriding     = DripFieldGet<bool>(tool, DripCheat::ENABLE_DAMAGE_OVERRIDING);
    g_CheatSnap.damageOverridingValue      = DripFieldGet<int32_t>(tool, DripCheat::DAMAGE_OVERRIDING_VALUE);
    g_CheatSnap.enableHpOverriding         = DripFieldGet<bool>(tool, DripCheat::ENABLE_HP_OVERRIDING);
    g_CheatSnap.hpOverridingValue          = DripFieldGet<int32_t>(tool, DripCheat::HP_OVERRIDING_VALUE);
    g_CheatSnap.activeSkillFreeCast        = DripFieldGet<bool>(tool, DripCheat::ACTIVE_SKILL_FREE_CAST);
    g_CheatSnap.bypassSkillRarity          = DripFieldGet<bool>(tool, DripCheat::BYPASS_SKILL_RARITY);
    g_CheatSnap.openAllMap                 = DripFieldGet<bool>(tool, DripCheat::OPEN_ALL_MAP);
    g_CheatSnap.enableTimeOffset           = DripFieldGet<bool>(tool, DripCheat::ENABLE_TIME_OFFSET);
    g_CheatSnap.offsetDays                 = DripFieldGet<int32_t>(tool, DripCheat::OFFSET_DAYS);
    g_CheatSnap.offsetHours                = DripFieldGet<int32_t>(tool, DripCheat::OFFSET_HOURS);
    g_CheatSnap.enableMonsterInstantDeath  = DripFieldGet<bool>(tool, DripCheat::ENABLE_MONSTER_INSTANT_DEATH);
    g_CheatSnap.blockInputMonster          = DripFieldGet<bool>(tool, DripCheat::BLOCK_INPUT_MONSTER);
    g_CheatSnap.turnOffTakeDmg             = DripFieldGet<bool>(tool, DripCheat::TURN_OFF_TAKE_DMG);
    g_CheatSnap.viewID                     = DripFieldGet<bool>(tool, DripCheat::VIEW_ID);
    g_CheatSnap.valid = true;
    LOGI("CheatTool instance resolved: %p", tool);
}

// Called from the worker thread - never from a hook (no locks, no allocs).
static void DripCheatSync() {
    void *tool = DripGetCheatTool();
    if (tool == nullptr) {
        g_HackToolReady = false;
        return;
    }
    g_HackToolReady = true;
    if (!g_CheatSnap.valid || g_CheatSnap.tool != tool) DripCheatCapture(tool);

    DripFieldSet<bool>(tool, DripCheat::TURN_OFF_TAKE_DMG,
                       g_GodMode ? true : g_CheatSnap.turnOffTakeDmg);
    DripFieldSet<bool>(tool, DripCheat::ENABLE_HP_OVERRIDING,
                       g_GodMode ? true : g_CheatSnap.enableHpOverriding);
    DripFieldSet<int32_t>(tool, DripCheat::HP_OVERRIDING_VALUE,
                          g_GodMode ? g_GodModeHp : g_CheatSnap.hpOverridingValue);

    DripFieldSet<bool>(tool, DripCheat::ENABLE_DAMAGE_OVERRIDING,
                       g_HighDamage ? true : g_CheatSnap.enableDamageOverriding);
    DripFieldSet<int32_t>(tool, DripCheat::DAMAGE_OVERRIDING_VALUE,
                          g_HighDamage ? g_DamageOverride : g_CheatSnap.damageOverridingValue);

    DripFieldSet<bool>(tool, DripCheat::ENABLE_MONSTER_INSTANT_DEATH,
                       g_InstantWin ? true : g_CheatSnap.enableMonsterInstantDeath);
    DripFieldSet<bool>(tool, DripCheat::BLOCK_INPUT_MONSTER,
                       g_EnemyNoAttack ? true : g_CheatSnap.blockInputMonster);
    DripFieldSet<bool>(tool, DripCheat::ACTIVE_SKILL_FREE_CAST,
                       g_SkillNoCooldown ? true : g_CheatSnap.activeSkillFreeCast);
    DripFieldSet<bool>(tool, DripCheat::OPEN_ALL_MAP,
                       g_UnlockAllMaps ? true : g_CheatSnap.openAllMap);
    DripFieldSet<bool>(tool, DripCheat::BYPASS_SKILL_RARITY,
                       g_AllRarity ? true : g_CheatSnap.bypassSkillRarity);
    DripFieldSet<bool>(tool, DripCheat::VIEW_ID,
                       g_DevMode ? true : g_CheatSnap.viewID);

    DripFieldSet<bool>(tool, DripCheat::ENABLE_TIME_OFFSET,
                       g_TimeOffset ? true : g_CheatSnap.enableTimeOffset);
    DripFieldSet<int32_t>(tool, DripCheat::OFFSET_DAYS,
                          g_TimeOffset ? g_OffsetDays : g_CheatSnap.offsetDays);
    DripFieldSet<int32_t>(tool, DripCheat::OFFSET_HOURS,
                          g_TimeOffset ? g_OffsetHours : g_CheatSnap.offsetHours);
}

// ---------------------------------------------------------------------------
// install
// ---------------------------------------------------------------------------
static bool DripHookMethod(const char *image, const char *ns, const char *cls, const char *method,
                           int paramCount, dobby_dummy_func_t hookFn, dobby_dummy_func_t *origFn) {
    void *target = Il2CppGetMethodOffset(image, ns, cls, method, paramCount);
    if (target == nullptr) {
        LOGI("offset 0: %s::%s", cls, method);
        g_HooksSkipped++;
        return false;
    }
    int rc = DobbyHook(target, hookFn, origFn);
    if (rc != 0) {
        LOGE("DobbyHook failed rc=%d %s::%s", rc, cls, method);
        g_HooksSkipped++;
        return false;
    }
    LOGI("hooked %s::%s @ %p", cls, method, target);
    g_HooksInstalled++;
    return true;
}

static void DripInstallHooks() {
    const char *img = DripOffsets::CS_IMAGE;

    // UnityEngine ---------------------------------------------------------
    DripHookMethod(DripOffsets::TIME_IMAGE, DripOffsets::TIME_NS, DripOffsets::TIME_CLASS,
                   "set_timeScale", 1, (dobby_dummy_func_t) hook_set_timeScale, (dobby_dummy_func_t *) &orig_set_timeScale);
    DripHookMethod(DripOffsets::INPUT_IMAGE, DripOffsets::INPUT_NS, DripOffsets::INPUT_CLASS,
                   "GetTouch", 1, (dobby_dummy_func_t) hook_GetTouch, (dobby_dummy_func_t *) &orig_GetTouch);

    // Stats ---------------------------------------------------------------
    DripHookMethod(img, "SH.Combat.Stats", "Stats",
                   "get_BakedFloatValue", 0, (dobby_dummy_func_t) hook_get_BakedFloatValue, (dobby_dummy_func_t *) &orig_get_BakedFloatValue);

    // Cooldowns -----------------------------------------------------------
    DripHookMethod(img, "ES.Core.Skills.Cooldowns", "TimeCooldown",
                   "Remaining", 0, (dobby_dummy_func_t) hook_TimeCooldown_Remaining, (dobby_dummy_func_t *) &orig_TimeCooldown_Remaining);
    DripHookMethod(img, "ES.Core.Skills.Cooldowns", "TimeCooldown",
                   "IsComplete", 0, (dobby_dummy_func_t) hook_TimeCooldown_IsComplete, (dobby_dummy_func_t *) &orig_TimeCooldown_IsComplete);

    // Character data ------------------------------------------------------
    DripHookMethod(img, "EntrySystem", "MainCharacterData",
                   "GetLevel", 0, (dobby_dummy_func_t) hook_GetLevel, (dobby_dummy_func_t *) &orig_GetLevel);
    DripHookMethod(img, "EntrySystem", "MainCharacterData",
                   "GetPlayTimeAsMinutes", 0, (dobby_dummy_func_t) hook_GetPlayTimeAsMinutes, (dobby_dummy_func_t *) &orig_GetPlayTimeAsMinutes);
    DripHookMethod(img, "EntrySystem", "MainCharacterData",
                   "GetPlayTime", 0, (dobby_dummy_func_t) hook_GetPlayTime, (dobby_dummy_func_t *) &orig_GetPlayTime);

    // Map / unlocks -------------------------------------------------------
    DripHookMethod(img, "WorldMap", "WorldMapData",
                   "GetCollectedStars", 0, (dobby_dummy_func_t) hook_GetCollectedStars, (dobby_dummy_func_t *) &orig_GetCollectedStars);
    DripHookMethod(img, "SH.Feature.Costume", "CostumeData",
                   "IsUnlockedColor", 2, (dobby_dummy_func_t) hook_IsUnlockedColor, (dobby_dummy_func_t *) &orig_IsUnlockedColor);
    DripHookMethod(img, "SH.Feature.FU", "FeatureUnlockedData",
                   "HasUnlocked", 1, (dobby_dummy_func_t) hook_HasUnlocked, (dobby_dummy_func_t *) &orig_HasUnlocked);

    // Keys ---------------------------------------------------------------
    DripHookMethod(img, "SH.Key", "KeyData",
                   "CurrentKeyNow", 0, (dobby_dummy_func_t) hook_CurrentKeyNow, (dobby_dummy_func_t *) &orig_CurrentKeyNow);
    DripHookMethod(img, "SH.Key", "KeyData",
                   "ConsumeKey", 1, (dobby_dummy_func_t) hook_ConsumeKey, (dobby_dummy_func_t *) &orig_ConsumeKey);

    // get_MaxKey is not hooked, it is *called* from hook_CurrentKeyNow.
    orig_get_MaxKey = (int (*)(void *)) Il2CppGetMethodOffset(img, "SH.Key", "KeyData", "get_MaxKey", 0);
    if (orig_get_MaxKey == nullptr) LOGI("offset 0: KeyData::get_MaxKey");

    snprintf(g_StatusLine, sizeof(g_StatusLine), "hooks: %d installed / %d skipped",
             g_HooksInstalled, g_HooksSkipped);
    LOGI("%s", g_StatusLine);
}
