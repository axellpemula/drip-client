// ---------------------------------------------------------------------------
// Struct/Offsets.gen.h - GENERATED FILE, do not edit by hand.
//
// Every field offset the mod uses, read straight out of
// dump/dump_il2cpp.cs. The offsets are relative to the Il2CppObject
// pointer (klass @0x00, monitor @0x08, first field @0x10).
//
// Regenerate : tools/mine.sh offsets
// Drift check: tools/mine.sh offsets --check   (CI runs this)
//
// Feature code never uses these numbers directly: Struct/Offsets.h wraps
// each one in a DripOff::Field, which resolves the *live* offset from
// il2cpp metadata at runtime and only falls back to the value below.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>

namespace DripOffGen {

// SH.CB.HT.CheatTool  (dump/dump_il2cpp.cs:155072, 99 fields)
namespace CheatTool {
    constexpr size_t enableComboUI                      = 0x18;  // dump:155075  b
    constexpr char   enableComboUI_kind                 = 'b';
    constexpr size_t enableBossAppearFx                 = 0x19;  // dump:155076  b
    constexpr char   enableBossAppearFx_kind            = 'b';
    constexpr size_t enableSlowmotionWhenWin            = 0x1A;  // dump:155077  b
    constexpr char   enableSlowmotionWhenWin_kind       = 'b';
    constexpr size_t enableWinPopup                     = 0x1B;  // dump:155078  b
    constexpr char   enableWinPopup_kind                = 'b';
    constexpr size_t enableDamageOverriding             = 0x1C;  // dump:155079  b
    constexpr char   enableDamageOverriding_kind        = 'b';
    constexpr size_t damageOverridingValue              = 0x20;  // dump:155080  i
    constexpr char   damageOverridingValue_kind         = 'i';
    constexpr size_t critChanceOverriding               = 0x24;  // dump:155081  b
    constexpr char   critChanceOverriding_kind          = 'b';
    constexpr size_t critChance                         = 0x28;  // dump:155082  f
    constexpr char   critChance_kind                    = 'f';
    constexpr size_t skillCritChance                    = 0x2C;  // dump:155083  f
    constexpr char   skillCritChance_kind               = 'f';
    constexpr size_t enableHPOverriding                 = 0x30;  // dump:155084  b
    constexpr char   enableHPOverriding_kind            = 'b';
    constexpr size_t enableAncientWeapon                = 0x31;  // dump:155085  b
    constexpr char   enableAncientWeapon_kind           = 'b';
    constexpr size_t enableSpecificPhaseActiveEquipment = 0x32;  // dump:155086  b
    constexpr char   enableSpecificPhaseActiveEquipment_kind = 'b';
    constexpr size_t hpOverridingValue                  = 0x34;  // dump:155087  i
    constexpr char   hpOverridingValue_kind             = 'i';
    constexpr size_t globalSkill                        = 0x38;  // dump:155088  o
    constexpr char   globalSkill_kind                   = 'o';
    constexpr size_t globalSkillPlayer2                 = 0x40;  // dump:155089  o
    constexpr char   globalSkillPlayer2_kind            = 'o';
    constexpr size_t activeSkillFreeCast                = 0x48;  // dump:155090  b
    constexpr char   activeSkillFreeCast_kind           = 'b';
    constexpr size_t enableExpOverriding                = 0x49;  // dump:155091  b
    constexpr char   enableExpOverriding_kind           = 'b';
    constexpr size_t expOverridingValue                 = 0x4C;  // dump:155092  i
    constexpr char   expOverridingValue_kind            = 'i';
    constexpr size_t enableGoldOverriding               = 0x50;  // dump:155093  b
    constexpr char   enableGoldOverriding_kind          = 'b';
    constexpr size_t goldOverridingValue                = 0x54;  // dump:155094  i
    constexpr char   goldOverridingValue_kind           = 'i';
    constexpr size_t enableDropRateOverriding           = 0x58;  // dump:155095  b
    constexpr char   enableDropRateOverriding_kind      = 'b';
    constexpr size_t dropRateOverridingValue            = 0x5C;  // dump:155096  f
    constexpr char   dropRateOverridingValue_kind       = 'f';
    constexpr size_t enableDropCountOverriding          = 0x60;  // dump:155097  b
    constexpr char   enableDropCountOverriding_kind     = 'b';
    constexpr size_t dropCountOverridingValue           = 0x64;  // dump:155098  i
    constexpr char   dropCountOverridingValue_kind      = 'i';
    constexpr size_t enableWeightOverriding             = 0x68;  // dump:155099  b
    constexpr char   enableWeightOverriding_kind        = 'b';
    constexpr size_t enableImmuneOverriding             = 0x69;  // dump:155100  b
    constexpr char   enableImmuneOverriding_kind        = 'b';
    constexpr size_t knockbackWeightOverridingLevel     = 0x6C;  // dump:155101  o
    constexpr char   knockbackWeightOverridingLevel_kind = 'o';
    constexpr size_t knockdownWeightOverridingLevel     = 0x70;  // dump:155102  o
    constexpr char   knockdownWeightOverridingLevel_kind = 'o';
    constexpr size_t shackleWeightOverridingLevel       = 0x74;  // dump:155103  o
    constexpr char   shackleWeightOverridingLevel_kind  = 'o';
    constexpr size_t overrideAI                         = 0x78;  // dump:155104  b
    constexpr char   overrideAI_kind                    = 'b';
    constexpr size_t AIName                             = 0x80;  // dump:155105  o
    constexpr char   AIName_kind                        = 'o';
    constexpr size_t timeScaleStep                      = 0x88;  // dump:155106  f
    constexpr char   timeScaleStep_kind                 = 'f';
    constexpr size_t overrideCombos                     = 0x8C;  // dump:155107  b
    constexpr char   overrideCombos_kind                = 'b';
    constexpr size_t bypassSkillRarity                  = 0x8D;  // dump:155108  b
    constexpr char   bypassSkillRarity_kind             = 'b';
    constexpr size_t openAllMap                         = 0x8E;  // dump:155109  b
    constexpr char   openAllMap_kind                    = 'b';
    constexpr size_t airAttackProfiles                  = 0x90;  // dump:155110  o
    constexpr char   airAttackProfiles_kind             = 'o';
    constexpr size_t dashAttackProfiles                 = 0x98;  // dump:155111  o
    constexpr char   dashAttackProfiles_kind            = 'o';
    constexpr size_t normalAttackProfiles               = 0xA0;  // dump:155112  o
    constexpr char   normalAttackProfiles_kind          = 'o';
    constexpr size_t enableTimeOffset                   = 0xA8;  // dump:155113  b
    constexpr char   enableTimeOffset_kind              = 'b';
    constexpr size_t offsetDays                         = 0xAC;  // dump:155114  i
    constexpr char   offsetDays_kind                    = 'i';
    constexpr size_t offsetHours                        = 0xB0;  // dump:155115  i
    constexpr char   offsetHours_kind                   = 'i';
    constexpr size_t offsetMinutes                      = 0xB4;  // dump:155116  i
    constexpr char   offsetMinutes_kind                 = 'i';
    constexpr size_t offsetSeconds                      = 0xB8;  // dump:155117  i
    constexpr char   offsetSeconds_kind                 = 'i';
    constexpr size_t enableOverrideSeasonCount          = 0xBC;  // dump:155118  b
    constexpr char   enableOverrideSeasonCount_kind     = 'b';
    constexpr size_t overrideSeasonCount                = 0xC0;  // dump:155119  i
    constexpr char   overrideSeasonCount_kind           = 'i';
    constexpr size_t enableOverrideDetailLevel          = 0xC4;  // dump:155120  b
    constexpr char   enableOverrideDetailLevel_kind     = 'b';
    constexpr size_t overrideDetailLevel                = 0xC8;  // dump:155121  o
    constexpr char   overrideDetailLevel_kind           = 'o';
    constexpr size_t disableCacheAI                     = 0xCC;  // dump:155122  b
    constexpr char   disableCacheAI_kind                = 'b';
    constexpr size_t disableEquippedSkillFilter         = 0xCD;  // dump:155123  b
    constexpr char   disableEquippedSkillFilter_kind    = 'b';
    constexpr size_t enablePotionQuantityOverriding     = 0xCE;  // dump:155124  b
    constexpr char   enablePotionQuantityOverriding_kind = 'b';
    constexpr size_t potionQuantityOverridingValue      = 0xD0;  // dump:155125  i
    constexpr char   potionQuantityOverridingValue_kind = 'i';
    constexpr size_t ignoreSkillUnlockLevel             = 0xD4;  // dump:155126  b
    constexpr char   ignoreSkillUnlockLevel_kind        = 'b';
    constexpr size_t enablePlayerPowerReport            = 0xD5;  // dump:155127  b
    constexpr char   enablePlayerPowerReport_kind       = 'b';
    constexpr size_t bypassCheckRandomSeed              = 0xD6;  // dump:155128  b
    constexpr char   bypassCheckRandomSeed_kind         = 'b';
    constexpr size_t enableUploadTowerCharacterData     = 0xD7;  // dump:155129  b
    constexpr char   enableUploadTowerCharacterData_kind = 'b';
    constexpr size_t enableMonsterInstantDeath          = 0xD8;  // dump:155130  b
    constexpr char   enableMonsterInstantDeath_kind     = 'b';
    constexpr size_t disableTowerLeaderboardTierRequire = 0xD9;  // dump:155131  b
    constexpr char   disableTowerLeaderboardTierRequire_kind = 'b';
    constexpr size_t forceUnlockTowerDifficulty         = 0xDA;  // dump:155132  b
    constexpr char   forceUnlockTowerDifficulty_kind    = 'b';
    constexpr size_t enableArena2PInterface             = 0xDB;  // dump:155133  b
    constexpr char   enableArena2PInterface_kind        = 'b';
    constexpr size_t enableOverrideArenaStarGain        = 0xDC;  // dump:155134  b
    constexpr char   enableOverrideArenaStarGain_kind   = 'b';
    constexpr size_t overrideArenaStarGain              = 0xE0;  // dump:155135  i
    constexpr char   overrideArenaStarGain_kind         = 'i';
    constexpr size_t enableOverrideCountry              = 0xE4;  // dump:155136  b
    constexpr char   enableOverrideCountry_kind         = 'b';
    constexpr size_t overrideCountry                    = 0xE8;  // dump:155137  o
    constexpr char   overrideCountry_kind               = 'o';
    constexpr size_t enableOverrideIAPMode              = 0xF0;  // dump:155138  b
    constexpr char   enableOverrideIAPMode_kind         = 'b';
    constexpr size_t IApMode                            = 0xF4;  // dump:155139  i
    constexpr char   IApMode_kind                       = 'i';
    constexpr size_t enableBattleUi                     = 0xF8;  // dump:155140  b
    constexpr char   enableBattleUi_kind                = 'b';
    constexpr size_t battleUiGroup                      = 0xFC;  // dump:155141  i
    constexpr char   battleUiGroup_kind                 = 'i';
    constexpr size_t showEquipmentIdLabel               = 0x100;  // dump:155142  b
    constexpr char   showEquipmentIdLabel_kind          = 'b';
    constexpr size_t explodingCardBombRate              = 0x101;  // dump:155143  b
    constexpr char   explodingCardBombRate_kind         = 'b';
    constexpr size_t enableOverrideSurvivalTrait        = 0x102;  // dump:155144  b
    constexpr char   enableOverrideSurvivalTrait_kind   = 'b';
    constexpr size_t overrideSurvivalTraits             = 0x108;  // dump:155145  o
    constexpr char   overrideSurvivalTraits_kind        = 'o';
    constexpr size_t enableOverrideSurvivalMaxWave      = 0x110;  // dump:155146  b
    constexpr char   enableOverrideSurvivalMaxWave_kind = 'b';
    constexpr size_t overrideSurvivalMaxWave            = 0x114;  // dump:155147  i
    constexpr char   overrideSurvivalMaxWave_kind       = 'i';
    constexpr size_t overrideBombRate                   = 0x118;  // dump:155148  b
    constexpr char   overrideBombRate_kind              = 'b';
    constexpr size_t bombRate                           = 0x11C;  // dump:155149  f
    constexpr char   bombRate_kind                      = 'f';
    constexpr size_t enableLogEnergy                    = 0x120;  // dump:155150  b
    constexpr char   enableLogEnergy_kind               = 'b';
    constexpr size_t enableLogSpiritEnergy              = 0x121;  // dump:155151  b
    constexpr char   enableLogSpiritEnergy_kind         = 'b';
    constexpr size_t enableLogSetBonus                  = 0x122;  // dump:155152  b
    constexpr char   enableLogSetBonus_kind             = 'b';
    constexpr size_t enableOverrideSphere               = 0x123;  // dump:155153  b
    constexpr char   enableOverrideSphere_kind          = 'b';
    constexpr size_t forEnableCheckHack                 = 0x124;  // dump:155154  b
    constexpr char   forEnableCheckHack_kind            = 'b';
    constexpr size_t disable3DMapBatching               = 0x125;  // dump:155155  b
    constexpr char   disable3DMapBatching_kind          = 'b';
    constexpr size_t enableLogDamage                    = 0x126;  // dump:155156  b
    constexpr char   enableLogDamage_kind               = 'b';
    constexpr size_t enableLogHealing                   = 0x127;  // dump:155157  b
    constexpr char   enableLogHealing_kind              = 'b';
    constexpr size_t enableLogLostHP                    = 0x128;  // dump:155158  b
    constexpr char   enableLogLostHP_kind               = 'b';
    constexpr size_t enableLogByCombo                   = 0x129;  // dump:155159  b
    constexpr char   enableLogByCombo_kind              = 'b';
    constexpr size_t blockInputMonster                  = 0x12A;  // dump:155160  b
    constexpr char   blockInputMonster_kind             = 'b';
    constexpr size_t durationCombo                      = 0x12C;  // dump:155161  f
    constexpr char   durationCombo_kind                 = 'f';
    constexpr size_t antiDeathBlind                     = 0x130;  // dump:155162  b
    constexpr char   antiDeathBlind_kind                = 'b';
    constexpr size_t antiBloodDecay                     = 0x131;  // dump:155163  b
    constexpr char   antiBloodDecay_kind                = 'b';
    constexpr size_t overrideShopCardLegendaryRate      = 0x132;  // dump:155164  b
    constexpr char   overrideShopCardLegendaryRate_kind = 'b';
    constexpr size_t shopCardLegendaryRate              = 0x134;  // dump:155165  f
    constexpr char   shopCardLegendaryRate_kind         = 'f';
    constexpr size_t overrideSpheres                    = 0x138;  // dump:155166  o
    constexpr char   overrideSpheres_kind               = 'o';
    constexpr size_t CostumeStatCheatData               = 0x140;  // dump:155167  o
    constexpr char   CostumeStatCheatData_kind          = 'o';
    constexpr size_t forceEnableCheckIapReceipt         = 0x148;  // dump:155168  b
    constexpr char   forceEnableCheckIapReceipt_kind    = 'b';
    constexpr size_t clearLog                           = 0x149;  // dump:155169  b
    constexpr char   clearLog_kind                      = 'b';
    constexpr size_t disablePassive                     = 0x14A;  // dump:155170  b
    constexpr char   disablePassive_kind                = 'b';
    constexpr size_t turnOffRandomDmg                   = 0x14B;  // dump:155171  b
    constexpr char   turnOffRandomDmg_kind              = 'b';
    constexpr size_t turnOffTakeDmg                     = 0x14C;  // dump:155172  b
    constexpr char   turnOffTakeDmg_kind                = 'b';
    constexpr size_t viewID                             = 0x14D;  // dump:155173  b
    constexpr char   viewID_kind                        = 'b';
}

// SH.Combat.Stats.Stats  (dump/dump_il2cpp.cs:164532, 15 fields)
namespace Stats {
    constexpr size_t type                               = 0x10;  // dump:164535  i
    constexpr char   type_kind                          = 'i';
    constexpr size_t baseFloatValue                     = 0x18;  // dump:164536  o
    constexpr char   baseFloatValue_kind                = 'o';
    constexpr size_t mode                               = 0x20;  // dump:164537  i
    constexpr char   mode_kind                          = 'i';
    constexpr size_t bakedFloatValue                    = 0x28;  // dump:164538  o
    constexpr char   bakedFloatValue_kind               = 'o';
    constexpr size_t baseBoolValue                      = 0x30;  // dump:164539  b
    constexpr char   baseBoolValue_kind                 = 'b';
    constexpr size_t bakedBoolValue                     = 0x31;  // dump:164540  b
    constexpr char   bakedBoolValue_kind                = 'b';
    constexpr size_t baseIntValue                       = 0x38;  // dump:164541  o
    constexpr char   baseIntValue_kind                  = 'o';
    constexpr size_t bakedIntValue                      = 0x40;  // dump:164542  o
    constexpr char   bakedIntValue_kind                 = 'o';
    constexpr size_t modifiers                          = 0x48;  // dump:164543  o
    constexpr char   modifiers_kind                     = 'o';
    constexpr size_t min                                = 0x50;  // dump:164544  i
    constexpr char   min_kind                           = 'i';
    constexpr size_t max                                = 0x54;  // dump:164545  i
    constexpr char   max_kind                           = 'i';
    constexpr size_t maxFloat                           = 0x58;  // dump:164546  f
    constexpr char   maxFloat_kind                      = 'f';
    constexpr size_t overriddenFloatValue               = 0x60;  // dump:164547  o
    constexpr char   overriddenFloatValue_kind          = 'o';
    constexpr size_t overriddenIntValue                 = 0x68;  // dump:164548  o
    constexpr char   overriddenIntValue_kind            = 'o';
    constexpr size_t isValueOverridden                  = 0x70;  // dump:164549  b
    constexpr char   isValueOverridden_kind             = 'b';
}

// SH.CO.U.ScriptableObjectData  (dump/dump_il2cpp.cs:151931, 20 fields)
namespace ScriptableObjectData {
    constexpr size_t FOLDER                             = 0x00;  // dump:151934  o
    constexpr char   FOLDER_kind                        = 'o';
    constexpr size_t AI_TOOL_PATH                       = 0x08;  // dump:151935  o
    constexpr char   AI_TOOL_PATH_kind                  = 'o';
    constexpr size_t GAME_AILOG_PATH                    = 0x10;  // dump:151936  o
    constexpr char   GAME_AILOG_PATH_kind               = 'o';
    constexpr size_t HUD_CONFIG_PATH                    = 0x18;  // dump:151937  o
    constexpr char   HUD_CONFIG_PATH_kind               = 'o';
    constexpr size_t HACK_TOOL_PATH                     = 0x20;  // dump:151938  o
    constexpr char   HACK_TOOL_PATH_kind                = 'o';
    constexpr size_t EFFECT_CONFIG_PATH                 = 0x28;  // dump:151939  o
    constexpr char   EFFECT_CONFIG_PATH_kind            = 'o';
    constexpr size_t SOUND_CONFIG_PATH                  = 0x30;  // dump:151940  o
    constexpr char   SOUND_CONFIG_PATH_kind             = 'o';
    constexpr size_t ENVIRONMENT_CONFIG_PATH            = 0x38;  // dump:151941  o
    constexpr char   ENVIRONMENT_CONFIG_PATH_kind       = 'o';
    constexpr size_t RESOURCES_MODE_CONFIG_PATH         = 0x40;  // dump:151942  o
    constexpr char   RESOURCES_MODE_CONFIG_PATH_kind    = 'o';
    constexpr size_t POST_PROCESS_RESOURCES_PATH        = 0x48;  // dump:151943  o
    constexpr char   POST_PROCESS_RESOURCES_PATH_kind   = 'o';
    constexpr size_t ENERGY_BAR_CONFIG_PATH             = 0x50;  // dump:151944  o
    constexpr char   ENERGY_BAR_CONFIG_PATH_kind        = 'o';
    constexpr size_t HudConfig                          = 0x58;  // dump:151945  o
    constexpr char   HudConfig_kind                     = 'o';
    constexpr size_t HackTool                           = 0x60;  // dump:151946  o
    constexpr char   HackTool_kind                      = 'o';
    constexpr size_t SkillDataTable                     = 0x68;  // dump:151947  o
    constexpr char   SkillDataTable_kind                = 'o';
    constexpr size_t EffectConfig                       = 0x70;  // dump:151948  o
    constexpr char   EffectConfig_kind                  = 'o';
    constexpr size_t SoundConfig                        = 0x78;  // dump:151949  o
    constexpr char   SoundConfig_kind                   = 'o';
    constexpr size_t EnvironmentConfig                  = 0x80;  // dump:151950  o
    constexpr char   EnvironmentConfig_kind             = 'o';
    constexpr size_t ResourcesModeConfig                = 0x88;  // dump:151951  o
    constexpr char   ResourcesModeConfig_kind           = 'o';
    constexpr size_t PostProcessResourcesConfig         = 0x90;  // dump:151952  o
    constexpr char   PostProcessResourcesConfig_kind    = 'o';
    constexpr size_t EnergyBarConfig                    = 0x98;  // dump:151953  o
    constexpr char   EnergyBarConfig_kind               = 'o';
}

}  // namespace DripOffGen

// 134 dumped fields above get compiled in; the ones the menu reads are
// registered with DripOff::Field in Struct/Class.h.
