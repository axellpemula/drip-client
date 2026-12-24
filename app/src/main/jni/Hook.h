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
    const int type = DripFieldGet<int32_t>(_this, DripStatsFields::TYPE);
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
// SECOND DUMP PASS - the six features that the first pass marked KOSONG/DEFER
// but that do have a hookable, dump-verified surface. Same rules as above:
// null `_this` guard, toggle off -> original, types straight from the dump.
// ---------------------------------------------------------------------------

// #7  dump/dump_il2cpp.cs:35680  Tower.Command::ShowBannedPopupCmd::Execute()
//     dump/dump_il2cpp.cs:33542  Tower.Signal::OnBannedByBlacklistCmd::Execute()
// The ban popup is just a command; a command that never runs cannot show a ban
// screen, and the blacklist handler cannot act on the player.
static void (*orig_BannedPopup_Execute)(void *) = nullptr;
static void hook_BannedPopup_Execute(void *_this) {
    if (_this == nullptr) return;
    if (g_Unbanned) return;                 // swallow the popup
    if (orig_BannedPopup_Execute != nullptr) orig_BannedPopup_Execute(_this);
}

static void (*orig_BannedBlacklist_Execute)(void *) = nullptr;
static void hook_BannedBlacklist_Execute(void *_this) {
    if (_this == nullptr) return;
    if (g_Unbanned) return;
    if (orig_BannedBlacklist_Execute != nullptr) orig_BannedBlacklist_Execute(_this);
}

// #15 dump/dump_il2cpp.cs:219544
//     SH.Feature.Sphere::SphereUtils::IsValidElementToEquip(
//         SphereId, EquipmentConfigId, CharacterId, ConfigManager) -> bool
// All three ids are dumped as classes, so they arrive as plain pointers and a
// pass-through signature cannot corrupt the ABI.
static bool (*orig_IsValidElementToEquip)(void *, void *, void *, void *) = nullptr;
static bool hook_IsValidElementToEquip(void *sphereId, void *equipmentConfigId,
                                      void *characterId, void *configManager) {
    if (g_CoreAllElements) return true;
    if (orig_IsValidElementToEquip != nullptr)
        return orig_IsValidElementToEquip(sphereId, equipmentConfigId, characterId, configManager);
    return false;
}

// #18 dump/dump_il2cpp.cs:316588  SH.Feature.Spirit.Command::AscendSpiritCmd::CheckEnoughMaterial()
//     dump/dump_il2cpp.cs:316795  SH.Feature.Spirit.Command::EvolveSpiritCmd::CheckEnoughMaterial()
//     dump/dump_il2cpp.cs:373539  SH.Feature.AncientWeapon::AscendAncientWeaponCmd::CheckEnoughMaterial()
//     dump/dump_il2cpp.cs:373858  SH.Feature.AncientWeapon::EvolveAncientWeaponCmd::CheckEnoughMaterial()
// Four private bool gates, no parameters: the cheapest possible hook. Returning
// true does not grant items, it only stops the command from refusing to run.
static bool (*orig_AscendSpirit_CheckMat)(void *) = nullptr;
static bool hook_AscendSpirit_CheckMat(void *_this) {
    if (g_FreeUpgradeSpirit) return true;
    if (orig_AscendSpirit_CheckMat != nullptr && _this != nullptr) return orig_AscendSpirit_CheckMat(_this);
    return false;
}

static bool (*orig_EvolveSpirit_CheckMat)(void *) = nullptr;
static bool hook_EvolveSpirit_CheckMat(void *_this) {
    if (g_FreeUpgradeSpirit) return true;
    if (orig_EvolveSpirit_CheckMat != nullptr && _this != nullptr) return orig_EvolveSpirit_CheckMat(_this);
    return false;
}

static bool (*orig_AscendAncientWeapon_CheckMat)(void *) = nullptr;
static bool hook_AscendAncientWeapon_CheckMat(void *_this) {
    if (g_FreeUpgradeSpirit) return true;
    if (orig_AscendAncientWeapon_CheckMat != nullptr && _this != nullptr) return orig_AscendAncientWeapon_CheckMat(_this);
    return false;
}

static bool (*orig_EvolveAncientWeapon_CheckMat)(void *) = nullptr;
static bool hook_EvolveAncientWeapon_CheckMat(void *_this) {
    if (g_FreeUpgradeSpirit) return true;
    if (orig_EvolveAncientWeapon_CheckMat != nullptr && _this != nullptr) return orig_EvolveAncientWeapon_CheckMat(_this);
    return false;
}

// #19 dump/dump_il2cpp.cs:320036  SH.Feature.E::AscendEquipmentCmd::CheckMaterial()
//     dump/dump_il2cpp.cs:320788  SH.Feature.E::EvolveEquipmentCmd::CheckMaterial()
//     dump/dump_il2cpp.cs:326791  SH.Feature.E::EquipmentUtilities::IsEnoughMaterialLevelUp(
//                                     EquipmentCollectData, MainCharacterData, ConfigManager) -> bool
// Same idea for set weapons / armor. The third one is static (no `_this`).
static bool (*orig_AscendEquipment_CheckMaterial)(void *) = nullptr;
static bool hook_AscendEquipment_CheckMaterial(void *_this) {
    if (g_FreeUpgradeSet) return true;
    if (orig_AscendEquipment_CheckMaterial != nullptr && _this != nullptr) return orig_AscendEquipment_CheckMaterial(_this);
    return false;
}

static bool (*orig_EvolveEquipment_CheckMaterial)(void *) = nullptr;
static bool hook_EvolveEquipment_CheckMaterial(void *_this) {
    if (g_FreeUpgradeSet) return true;
    if (orig_EvolveEquipment_CheckMaterial != nullptr && _this != nullptr) return orig_EvolveEquipment_CheckMaterial(_this);
    return false;
}

static bool (*orig_IsEnoughMaterialLevelUp)(void *, void *, void *) = nullptr;
static bool hook_IsEnoughMaterialLevelUp(void *equipmentCollectData, void *mainCharacterData,
                                        void *configManager) {
    if (g_FreeUpgradeSet) return true;
    if (orig_IsEnoughMaterialLevelUp != nullptr)
        return orig_IsEnoughMaterialLevelUp(equipmentCollectData, mainCharacterData, configManager);
    return false;
}

// brief #12  dump/dump_il2cpp.cs:295228
//     SH.Feature.CS::CharacterSelectionUtils::IsAvailableCreateFree(
//         int groupId, UserData, ConfigManager) -> bool   [static]
// The roster has no "owned" flag; this is the gate the character-selection UI
// asks before it lets you create a character without paying. Types: the int is
// a real int32 (not a pointer), the other two are classes.
static bool (*orig_IsAvailableCreateFree)(int, void *, void *) = nullptr;
static bool hook_IsAvailableCreateFree(int groupId, void *userData, void *configManager) {
    if (g_UnlockAllCharacters) return true;
    if (orig_IsAvailableCreateFree != nullptr)
        return orig_IsAvailableCreateFree(groupId, userData, configManager);
    return false;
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
    bool  enableExpOverriding;
    int   expOverridingValue;
    bool  bypassCheckRandomSeed;
    bool  overrideLegendaryRate;
    float legendaryRate;
};

static DripCheatSnapshot g_CheatSnap = {};

// ---------------------------------------------------------------------------
// offset-update mechanism (hard rule)
//
// Before a single field is read or written, every DripOff::Field the module
// compiled in is re-resolved from il2cpp metadata: if the game build moved a
// field, the live offset replaces the dumped one for the rest of the session.
// The dumped value in Struct/Offsets.gen.h stays as the fallback for the case
// where the metadata is not readable yet.
// ---------------------------------------------------------------------------
static void DripOffsetsUpdate() {
    DripOff::g_UpdatedByIl2Cpp = 0;
    DripOff::g_DriftedOffsets = 0;
    for (int i = 0; i < DripOff::g_FieldCount; ++i) {
        DripOff::Field *f = DripOff::g_Fields[i];
        size_t live = Il2CppGetFieldOffset(f->image, f->ns, f->cls, f->name);
        if (live == (size_t) -1 || live == 0) continue;   // keep the dumped offset
        f->liveOffset = live;
        DripOff::g_UpdatedByIl2Cpp++;
        if (live != f->dumpOffset && !f->driftLogged) {
            f->driftLogged = true;
            DripOff::g_DriftedOffsets++;
            LOGI("offset drift: %s::%s dump=0x%zX live=0x%zX (using live)",
                 f->cls, f->name, f->dumpOffset, live);
        }
    }
    g_OffsetResolved = DripOff::g_UpdatedByIl2Cpp;
    g_OffsetDrift = DripOff::g_DriftedOffsets;
    LOGI("offsets: %d/%d resolved from il2cpp, %d drifted from the dump",
         DripOff::g_UpdatedByIl2Cpp, DripOff::g_FieldCount, DripOff::g_DriftedOffsets);
}

// A bool that is not 0/1 means the offset no longer points at that field. The
// result is shown in the menu; DripCheatSetBool() refuses writes to any field
// that fails the check.
static void DripOffsetSelfCheck(void *tool) {
    if (tool == nullptr) return;
    int checked = 0, bad = 0;
    for (int i = 0; i < DripOff::g_FieldCount; ++i) {
        DripOff::Field *f = DripOff::g_Fields[i];
        if (f->kind != DripOff::KIND_BOOL) continue;
        checked++;
        if (!DripOff::ByteLooksLikeBool(tool, f->value())) {
            bad++;
            if (bad <= 8) LOGI("offset check failed: %s::%s @0x%zX", f->cls, f->name, f->value());
        }
    }
    g_OffsetFieldsChecked = checked;
    g_OffsetFieldsBad = bad;
    LOGI("offset self-check: %d bool fields, %d suspicious", checked, bad);
}

// The static field (dump/dump_il2cpp.cs:151946, 0x60) is one holder of the
// object; the game also keeps references in SH.C.I.InputState.hackTool (0xC0,
// dump 162430) and StartDungeonContextCommand.tool (0x160, dump 194873). If the
// runtime instance is not the object behind that static field, writing the
// static one changes nothing - every CheatTool-backed feature looks dead.
//
// So: capture the instance the game is actually handed
// (StartEntrySystemCommand::InitConfig(CheatTool), dump 99108), prefer it, and
// write both when they differ.
static void *g_ToolFromGame = nullptr;

static void *DripGetStaticCheatTool() {
    void *tool = nullptr;
    Il2CppGetStaticFieldValue(DripCheat::kImage, DripCheat::kHolderNs, DripCheat::kHolderCls,
                              DripCheat::kHolderFld, &tool);
    return tool;
}

static void *DripGetCheatTool() {
    return (g_ToolFromGame != nullptr) ? g_ToolFromGame : DripGetStaticCheatTool();
}

// dump/dump_il2cpp.cs:99108  EntrySystem.StartEntrySystemCommand::InitConfig(CheatTool)
// Pure pass-through: it only records which object the entry system was handed.
static void *(*orig_InitConfig)(void *, void *) = nullptr;

static void *hook_InitConfig(void *_this, void *cheatTool) {
    if (cheatTool != nullptr && cheatTool != g_ToolFromGame) {
        g_ToolFromGame = cheatTool;
        LOGI("CheatTool from the game: %p (static holder: %p)",
             cheatTool, DripGetStaticCheatTool());
    }
    return (orig_InitConfig != nullptr) ? orig_InitConfig(_this, cheatTool) : nullptr;
}

// Guarded write: a bool field is only written when the offset still lands on a
// 0/1 byte. If it does not, the offset layer is out of date for that field and
// the module refuses the write instead of flipping a random byte.
static inline void DripCheatSetBool(void *tool, DripOff::Field &field, bool value) {
    if (tool == nullptr) return;
    if (!DripOff::ByteLooksLikeBool(tool, field.value())) {
        g_OffsetWritesRefused++;
        LOGI("write refused: %s::%s @0x%zX is not a bool", field.cls, field.name, field.value());
        return;
    }
    DripFieldSet<bool>(tool, field, value);
}

static void DripCheatCapture(void *tool) {
    // offsets first: everything below reads through DripCheat::<FIELD>.value()
    DripOffsetsUpdate();
    DripOffsetSelfCheck(tool);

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
    g_CheatSnap.enableExpOverriding        = DripFieldGet<bool>(tool, DripCheat::ENABLE_EXP_OVERRIDING);
    g_CheatSnap.expOverridingValue         = DripFieldGet<int32_t>(tool, DripCheat::EXP_OVERRIDING_VALUE);
    g_CheatSnap.bypassCheckRandomSeed      = DripFieldGet<bool>(tool, DripCheat::BYPASS_CHECK_RANDOM_SEED);
    g_CheatSnap.overrideLegendaryRate      = DripFieldGet<bool>(tool, DripCheat::OVERRIDE_SHOP_CARD_LEGENDARY_RATE);
    g_CheatSnap.legendaryRate              = DripFieldGet<float>(tool, DripCheat::SHOP_CARD_LEGENDARY_RATE);
    g_CheatSnap.valid = true;
    LOGI("CheatTool instance resolved: %p", tool);
}

// Called from the worker thread - never from a hook (no locks, no allocs).
// ---------------------------------------------------------------------------
// #26 Unlimited tickets - dump/dump_il2cpp.cs:272287 / 275716
//   SH.Feature.GachaEvent.GachaEventData::GetCurrentTicket()      RVA 0x29A6F1C
//   SH.Feature.FortuneBox2.FortuneBox2EventData::GetCurrentTicket() RVA 0x29C03F8
//
// Both return EntrySystem.ProtectedInt (8-byte struct, dump:102892). The hook
// calls the game's own ProtectedInt.Parse() and returns that, so the string
// inside the struct is allocated and tracked by the runtime - nothing is
// fabricated in native code. If Parse did not resolve, the original runs.
// ---------------------------------------------------------------------------
static DripProtectedInt (*orig_GachaEventTicket)(void *) = nullptr;
static DripProtectedInt (*orig_FortuneBoxTicket)(void *) = nullptr;

static DripProtectedInt hook_GachaEventTicket(void *__this) {
    if (orig_GachaEventTicket == nullptr) return DripProtected::zero();
    if (g_UnlimitedTickets && DripProtected::ready())
        return DripProtected::make((long) g_TicketCount);
    return orig_GachaEventTicket(__this);
}

static DripProtectedInt hook_FortuneBoxTicket(void *__this) {
    if (orig_FortuneBoxTicket == nullptr) return DripProtected::zero();
    if (g_UnlimitedTickets && DripProtected::ready())
        return DripProtected::make((long) g_TicketCount);
    return orig_FortuneBoxTicket(__this);
}

// ---------------------------------------------------------------------------
// #27 Free ancient opals - dump/dump_il2cpp.cs:299868 (SH.Feature.MS)
//   ConsumeAncientOpalParameter::get_Value()   RVA 0x2A86F80
//
// The price of the purchase is this getter, so returning Parse(0) makes the
// purchase cost nothing while the rest of ConsumeAncientOpalCmd.Execute()
// (grant, save, metrics) still runs. Pricing it at 0 is honest: we change the
// price, not the "did it succeed" result.
// ---------------------------------------------------------------------------
static DripProtectedInt (*orig_OpalPrice)(void *) = nullptr;

static DripProtectedInt hook_OpalPrice(void *__this) {
    if (orig_OpalPrice == nullptr) return DripProtected::zero();
    if (g_FreeOpals && DripProtected::ready()) return DripProtected::make(0L);
    return orig_OpalPrice(__this);
}

// ---------------------------------------------------------------------------
// feature self-test
//
// "It does nothing" is not a usable bug report. Every feature reports one of:
//   off        - the toggle is off
//   ok         - toggle on and either the hook is installed or the field we
//                wrote reads back with the value we wrote
//   no-hook    - toggle on but the method never resolved (offset 0), so the
//                hook was never installed: the feature cannot work
//   stuck      - toggle on but the CheatTool field reads back differently,
//                i.e. the game overwrote it (or it is not the object the game
//                reads). The value is being written, the game ignores it.
// Shown in the settings page and logged once when a feature changes state.
// ---------------------------------------------------------------------------
enum DripFeatureState {
    DRIP_FS_OFF = 0,
    DRIP_FS_OK,
    DRIP_FS_NOHOOK,
    DRIP_FS_STUCK,
};

struct DripFeatureRow {
    const char       *name;
    DripFeatureState  state;
};

static DripFeatureRow g_FeatureRows[32];
static int g_FeatureRowCount = 0;
static unsigned char g_FeatureLastState[32] = {0};

static void DripFeaturePush(const char *name, DripFeatureState state) {
    if (g_FeatureRowCount >= (int) (sizeof(g_FeatureRows) / sizeof(g_FeatureRows[0]))) return;
    g_FeatureRows[g_FeatureRowCount].name = name;
    g_FeatureRows[g_FeatureRowCount].state = state;
    g_FeatureRowCount++;
}

// CheatTool-backed feature: read the field back and compare with what we wrote.
static DripFeatureState DripFieldState(void *tool, DripOff::Field &f, bool enabled) {
    if (!enabled) return DRIP_FS_OFF;
    if (tool == nullptr) return DRIP_FS_NOHOOK;
    return DripFieldGet<bool>(tool, f) ? DRIP_FS_OK : DRIP_FS_STUCK;
}

static DripFeatureState DripHookState(bool enabled, const void *origFn) {
    if (!enabled) return DRIP_FS_OFF;
    return (origFn != nullptr) ? DRIP_FS_OK : DRIP_FS_NOHOOK;
}

static void DripFeatureSelfTest(void *tool) {
    g_FeatureRowCount = 0;

    DripFeaturePush("God Mode", DripFieldState(tool, DripCheat::TURN_OFF_TAKE_DMG, g_GodMode));
    DripFeaturePush("High Damage", DripFieldState(tool, DripCheat::ENABLE_DAMAGE_OVERRIDING, g_HighDamage));
    DripFeaturePush("Instant Win", DripFieldState(tool, DripCheat::ENABLE_MONSTER_INSTANT_DEATH, g_InstantWin));
    DripFeaturePush("Enemies Cannot Attack", DripFieldState(tool, DripCheat::BLOCK_INPUT_MONSTER, g_EnemyNoAttack));

    DripFeaturePush("Skill No Cooldown", DripHookState(g_SkillNoCooldown, (const void *) orig_TimeCooldown_Remaining));
    DripFeaturePush("Attack Speed", DripHookState(g_AttackSpeedUp, (const void *) orig_get_BakedFloatValue));
    DripFeaturePush("Stats Scale", DripHookState(g_StatsScale, (const void *) orig_get_BakedFloatValue));
    DripFeaturePush("Game Speed", DripHookState(g_GameSpeed, (const void *) orig_set_timeScale));

    DripFeaturePush("Max Level (display)", DripHookState(g_LevelMax, (const void *) orig_GetLevel));
    DripFeaturePush("Set Playtime", DripHookState(g_SetPlaytime, (const void *) orig_GetPlayTimeAsMinutes));
    DripFeaturePush("Unlimited Keys", DripHookState(g_UnlimitedKeys, (const void *) orig_CurrentKeyNow));

    DripFeaturePush("Unlock All Maps", DripHookState(g_UnlockAllMaps, (const void *) orig_GetCollectedStars));
    DripFeaturePush("Level Max (EXP)", DripFieldState(tool, DripCheat::ENABLE_EXP_OVERRIDING, g_LevelMaxAll));
    DripFeaturePush("Free Ascend/Evolve (spirit)", DripHookState(g_FreeUpgradeSpirit, (const void *) orig_AscendSpirit_CheckMat));
    DripFeaturePush("Free Upgrade (set gear)", DripHookState(g_FreeUpgradeSet, (const void *) orig_IsEnoughMaterialLevelUp));

    DripFeaturePush("All Rarities", DripFieldState(tool, DripCheat::BYPASS_SKILL_RARITY, g_AllRarity));
    DripFeaturePush("Gacha Reward", DripFieldState(tool, DripCheat::BYPASS_CHECK_RANDOM_SEED, g_GachaReward));
    DripFeaturePush("Unlimited Tickets", DripHookState(g_UnlimitedTickets, (const void *) orig_GachaEventTicket));
    DripFeaturePush("Free Ancient Opals", DripHookState(g_FreeOpals, (const void *) orig_OpalPrice));

    DripFeaturePush("All Costume Colours", DripHookState(g_UnlockAllCostume, (const void *) orig_IsUnlockedColor));
    DripFeaturePush("All Characters", DripHookState(g_UnlockAllCharacters, (const void *) orig_IsAvailableCreateFree));
    DripFeaturePush("All Features", DripHookState(g_UnlockAllFeatures, (const void *) orig_HasUnlocked));

    DripFeaturePush("UnBanned Menu", DripHookState(g_Unbanned, (const void *) orig_BannedPopup_Execute));
    DripFeaturePush("Core Any Element", DripHookState(g_CoreAllElements, (const void *) orig_IsValidElementToEquip));

    DripFeaturePush("Server Time Offset", DripFieldState(tool, DripCheat::ENABLE_TIME_OFFSET, g_TimeOffset));
    DripFeaturePush("Developer Mode", DripFieldState(tool, DripCheat::VIEW_ID, g_DevMode));

    // log only transitions, so logcat stays readable
    for (int i = 0; i < g_FeatureRowCount; ++i) {
        unsigned char now = (unsigned char) g_FeatureRows[i].state;
        if (now != g_FeatureLastState[i]) {
            g_FeatureLastState[i] = now;
            if (now != DRIP_FS_OFF) {
                const char *label = (now == DRIP_FS_OK)      ? "ok"
                                  : (now == DRIP_FS_NOHOOK) ? "no-hook (offset 0)"
                                                            : "value not sticking";
                LOGI("feature %-28s %s", g_FeatureRows[i].name, label);
            }
        }
    }
}

static void DripCheatApply(void *tool) {
    DripCheatSetBool(tool, DripCheat::TURN_OFF_TAKE_DMG,
                       g_GodMode ? true : g_CheatSnap.turnOffTakeDmg);
    DripCheatSetBool(tool, DripCheat::ENABLE_HP_OVERRIDING,
                       g_GodMode ? true : g_CheatSnap.enableHpOverriding);
    DripFieldSet<int32_t>(tool, DripCheat::HP_OVERRIDING_VALUE,
                          g_GodMode ? g_GodModeHp : g_CheatSnap.hpOverridingValue);

    DripCheatSetBool(tool, DripCheat::ENABLE_DAMAGE_OVERRIDING,
                       g_HighDamage ? true : g_CheatSnap.enableDamageOverriding);
    DripFieldSet<int32_t>(tool, DripCheat::DAMAGE_OVERRIDING_VALUE,
                          g_HighDamage ? g_DamageOverride : g_CheatSnap.damageOverridingValue);

    DripCheatSetBool(tool, DripCheat::ENABLE_MONSTER_INSTANT_DEATH,
                       g_InstantWin ? true : g_CheatSnap.enableMonsterInstantDeath);
    DripCheatSetBool(tool, DripCheat::BLOCK_INPUT_MONSTER,
                       g_EnemyNoAttack ? true : g_CheatSnap.blockInputMonster);
    DripCheatSetBool(tool, DripCheat::ACTIVE_SKILL_FREE_CAST,
                       g_SkillNoCooldown ? true : g_CheatSnap.activeSkillFreeCast);
    DripCheatSetBool(tool, DripCheat::OPEN_ALL_MAP,
                       g_UnlockAllMaps ? true : g_CheatSnap.openAllMap);
    DripCheatSetBool(tool, DripCheat::BYPASS_SKILL_RARITY,
                       g_AllRarity ? true : g_CheatSnap.bypassSkillRarity);
    DripCheatSetBool(tool, DripCheat::VIEW_ID,
                       g_DevMode ? true : g_CheatSnap.viewID);

    DripCheatSetBool(tool, DripCheat::ENABLE_TIME_OFFSET,
                       g_TimeOffset ? true : g_CheatSnap.enableTimeOffset);
    DripFieldSet<int32_t>(tool, DripCheat::OFFSET_DAYS,
                          g_TimeOffset ? g_OffsetDays : g_CheatSnap.offsetDays);
    DripFieldSet<int32_t>(tool, DripCheat::OFFSET_HOURS,
                          g_TimeOffset ? g_OffsetHours : g_CheatSnap.offsetHours);

    // #8 - the game's own exp override (level max for every character)
    DripCheatSetBool(tool, DripCheat::ENABLE_EXP_OVERRIDING,
                       g_LevelMaxAll ? true : g_CheatSnap.enableExpOverriding);
    DripFieldSet<int32_t>(tool, DripCheat::EXP_OVERRIDING_VALUE,
                          g_LevelMaxAll ? g_LevelMaxAllExp : g_CheatSnap.expOverridingValue);

    // #17 - client-authoritative roll + forced legendary rate
    DripCheatSetBool(tool, DripCheat::BYPASS_CHECK_RANDOM_SEED,
                       g_GachaReward ? true : g_CheatSnap.bypassCheckRandomSeed);
    DripCheatSetBool(tool, DripCheat::OVERRIDE_SHOP_CARD_LEGENDARY_RATE,
                       g_GachaReward ? true : g_CheatSnap.overrideLegendaryRate);
    DripFieldSet<float>(tool, DripCheat::SHOP_CARD_LEGENDARY_RATE,
                        g_GachaReward ? g_GachaLegendaryRate : g_CheatSnap.legendaryRate);

}

static void DripCheatSync() {
    void *primary = DripGetCheatTool();
    void *secondary = DripGetStaticCheatTool();
    if (primary == nullptr && secondary == nullptr) {
        g_HackToolReady = false;
        DripFeatureSelfTest(nullptr);
        return;
    }
    if (primary == nullptr) primary = secondary;
    g_HackToolReady = true;
    if (!g_CheatSnap.valid || g_CheatSnap.tool != primary) DripCheatCapture(primary);

    // the instance the game uses, and the one behind the static field (they are
    // usually the same object; when they are not, both get the same values)
    DripCheatApply(primary);
    if (secondary != nullptr && secondary != primary) DripCheatApply(secondary);

    // report which of the above actually took effect
    DripFeatureSelfTest(primary);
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
    // lets the CheatTool writes reach the object the game actually uses
    DripHookMethod(img, "EntrySystem", "StartEntrySystemCommand",
                   "InitConfig", 1, (dobby_dummy_func_t) hook_InitConfig, (dobby_dummy_func_t *) &orig_InitConfig);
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

    // Second dump pass -----------------------------------------------------
    // #7 ban surface
    DripHookMethod(img, "Tower.Command", "ShowBannedPopupCmd",
                   "Execute", 0, (dobby_dummy_func_t) hook_BannedPopup_Execute, (dobby_dummy_func_t *) &orig_BannedPopup_Execute);
    DripHookMethod(img, "Tower.Signal", "OnBannedByBlacklistCmd",
                   "Execute", 0, (dobby_dummy_func_t) hook_BannedBlacklist_Execute, (dobby_dummy_func_t *) &orig_BannedBlacklist_Execute);

    // #15 element gate for cores / spheres
    DripHookMethod(img, "SH.Feature.Sphere", "SphereUtils",
                   "IsValidElementToEquip", 4, (dobby_dummy_func_t) hook_IsValidElementToEquip, (dobby_dummy_func_t *) &orig_IsValidElementToEquip);

    // #18 spirit + ancient weapon material gates
    DripHookMethod(img, "SH.Feature.Spirit.Command", "AscendSpiritCmd",
                   "CheckEnoughMaterial", 0, (dobby_dummy_func_t) hook_AscendSpirit_CheckMat, (dobby_dummy_func_t *) &orig_AscendSpirit_CheckMat);
    DripHookMethod(img, "SH.Feature.Spirit.Command", "EvolveSpiritCmd",
                   "CheckEnoughMaterial", 0, (dobby_dummy_func_t) hook_EvolveSpirit_CheckMat, (dobby_dummy_func_t *) &orig_EvolveSpirit_CheckMat);
    DripHookMethod(img, "SH.Feature.AncientWeapon", "AscendAncientWeaponCmd",
                   "CheckEnoughMaterial", 0, (dobby_dummy_func_t) hook_AscendAncientWeapon_CheckMat, (dobby_dummy_func_t *) &orig_AscendAncientWeapon_CheckMat);
    DripHookMethod(img, "SH.Feature.AncientWeapon", "EvolveAncientWeaponCmd",
                   "CheckEnoughMaterial", 0, (dobby_dummy_func_t) hook_EvolveAncientWeapon_CheckMat, (dobby_dummy_func_t *) &orig_EvolveAncientWeapon_CheckMat);

    // #19 set weapon / armor material gates
    DripHookMethod(img, "SH.Feature.E", "AscendEquipmentCmd",
                   "CheckMaterial", 0, (dobby_dummy_func_t) hook_AscendEquipment_CheckMaterial, (dobby_dummy_func_t *) &orig_AscendEquipment_CheckMaterial);
    DripHookMethod(img, "SH.Feature.E", "EvolveEquipmentCmd",
                   "CheckMaterial", 0, (dobby_dummy_func_t) hook_EvolveEquipment_CheckMaterial, (dobby_dummy_func_t *) &orig_EvolveEquipment_CheckMaterial);
    DripHookMethod(img, "SH.Feature.E", "EquipmentUtilities",
                   "IsEnoughMaterialLevelUp", 3, (dobby_dummy_func_t) hook_IsEnoughMaterialLevelUp, (dobby_dummy_func_t *) &orig_IsEnoughMaterialLevelUp);

    // brief #12 character unlock gate
    DripHookMethod(img, "SH.Feature.CS", "CharacterSelectionUtils",
                   "IsAvailableCreateFree", 3, (dobby_dummy_func_t) hook_IsAvailableCreateFree, (dobby_dummy_func_t *) &orig_IsAvailableCreateFree);

    // get_MaxKey is not hooked, it is *called* from hook_CurrentKeyNow.
    orig_get_MaxKey = (int (*)(void *)) Il2CppGetMethodOffset(img, "SH.Key", "KeyData", "get_MaxKey", 0);
    if (orig_get_MaxKey == nullptr) LOGI("offset 0: KeyData::get_MaxKey");

    // #26 / #27 need the game's own ProtectedInt.Parse to build the return
    // value; resolved by name, and the two hooks below fall back to the
    // original method when it is not available.
    DripProtected::parse = (DripProtected::ParseFn) Il2CppGetMethodOffset(
            DripProtected::kImage, DripProtected::kNs, DripProtected::kCls, "Parse", 1);
    if (DripProtected::parse == nullptr) {
        LOGI("offset 0: ProtectedInt::Parse");
        g_HooksSkipped++;
    } else {
        LOGI("ProtectedInt::Parse resolved: %p", (void *) DripProtected::parse);
    }

    DripHookMethod(img, "SH.Feature.GachaEvent", "GachaEventData",
                   "GetCurrentTicket", 0, (dobby_dummy_func_t) hook_GachaEventTicket, (dobby_dummy_func_t *) &orig_GachaEventTicket);
    DripHookMethod(img, "SH.Feature.FortuneBox2", "FortuneBox2EventData",
                   "GetCurrentTicket", 0, (dobby_dummy_func_t) hook_FortuneBoxTicket, (dobby_dummy_func_t *) &orig_FortuneBoxTicket);
    DripHookMethod(img, "SH.Feature.MS", "ConsumeAncientOpalParameter",
                   "get_Value", 0, (dobby_dummy_func_t) hook_OpalPrice, (dobby_dummy_func_t *) &orig_OpalPrice);

    snprintf(g_StatusLine, sizeof(g_StatusLine), "hooks: %d installed / %d skipped",
             g_HooksInstalled, g_HooksSkipped);
    LOGI("%s", g_StatusLine);
}
