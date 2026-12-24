#pragma once
// ---------------------------------------------------------------------------
// Misc.h - Drip Client :: Shadow Hunter: Lost World
//
// Single place for every menu toggle / value. Both Hook.h (the code that
// actually applies a feature) and ConstructMenu.h (the ImGui widgets) include
// this file, so what the user clicks and what the hack reads can never drift
// apart. The whole native module is one translation unit (Main.cpp), so plain
// definitions are enough - no extern dance.
// ---------------------------------------------------------------------------

#include "KhanhMods/Tools/Dobby/dobby.h"
#include "KittyMemory/KittyMemory.h"
#include "KittyMemory/KittyScanner.h"
#include "KittyMemory/MemoryPatch.h"

using KittyMemory::ProcMap;
using KittyScanner::RegisterNativeFn;

void hook(void *offset, void *ptr, void **orig) {
    DobbyHook(offset, ptr, orig);
}

uintptr_t string2Offset(const char *c) {
    int base = 16;
    static_assert(sizeof(uintptr_t) == sizeof(unsigned long) ||
                  sizeof(uintptr_t) == sizeof(unsigned long long),
                  "Please add string to handle conversion for this architecture.");
    if (sizeof(uintptr_t) == sizeof(unsigned long)) {
        return strtoul(c, nullptr, base);
    }
    return strtoull(c, nullptr, base);
}

#define HOOK_IL2CPP(offset, ptr, orig) hook((void *)(_Libil2cpp.startAddress + string2Offset(OBFUSCATE(offset))), (void *)ptr, (void **)&orig)

// ===========================================================================
// Menu state
// ===========================================================================
bool g_MenuOpen = true;         // main window visible
bool g_MenuIconOnly = false;    // collapsed to the floating button
bool g_ShowConsole = false;     // status/log tab

// --- Combat ---------------------------------------------------------------
bool  g_GodMode = false;              // CheatTool.turnOffTakeDmg + HP override
int   g_GodModeHp = 999999;           // CheatTool.hpOverridingValue
bool  g_HighDamage = false;           // CheatTool.enableDamageOverriding
int   g_DamageOverride = 999999;      // CheatTool.damageOverridingValue
bool  g_InstantWin = false;           // CheatTool.enableMonsterInstantDeath
bool  g_EnemyNoAttack = false;        // CheatTool.blockInputMonster
bool  g_SkillNoCooldown = false;      // TimeCooldown.Remaining -> 0 + CheatTool.activeSkillFreeCast
bool  g_AttackSpeedUp = false;
float g_AttackSpeedMul = 3.0f;
bool  g_StatsScale = false;
float g_StatsScaleMul = 5.0f;

// --- Re-audited feature set (second dump pass) ----------------------------
bool  g_Unbanned = false;              // #7  ShowBannedPopupCmd / OnBannedByBlacklistCmd
bool  g_LevelMaxAll = false;           // #8  CheatTool.enableExpOverriding
int   g_LevelMaxAllExp = 99999999;     //     CheatTool.expOverridingValue
bool  g_CoreAllElements = false;       // #15 SphereUtils.IsValidElementToEquip
bool  g_GachaReward = false;           // #17 bypassCheckRandomSeed + legendary rate
float g_GachaLegendaryRate = 1.0f;     //     CheatTool.shopCardLegendaryRate
bool  g_FreeUpgradeSpirit = false;     // #18 AscendSpirit/EvolveSpirit/Ascend+EvolveAncientWeapon
bool  g_FreeUpgradeSet = false;        // #19 IsEnoughMaterialLevelUp + Ascend/EvolveEquipment
bool  g_UnlockAllCharacters = false;   // brief #12 CharacterSelectionUtils.IsAvailableCreateFree
bool  g_UnlimitedTickets = false;      // #26 GachaEventData / FortuneBox2EventData.GetCurrentTicket
int   g_TicketCount = 9999;            //     -> ProtectedInt.Parse(ticket count)
bool  g_FreeOpals = false;             // #27 ConsumeAncientOpalParameter.get_Value -> Parse(0)

// --- Player ---------------------------------------------------------------
bool  g_LevelMax = false;             // MainCharacterData.GetLevel
int   g_LevelMaxValue = 999;          // float in the dump, int in the UI
bool  g_SetPlaytime = false;          // MainCharacterData.GetPlayTime(AsMinutes)
int   g_PlaytimeMinutes = 999999;
bool  g_UnlimitedKeys = false;        // KeyData.CurrentKeyNow / ConsumeKey
bool  g_GameSpeed = false;            // Time.set_timeScale
float g_GameSpeedMul = 2.0f;
bool  g_TimeOffset = false;           // CheatTool time offset (client clock)
int   g_OffsetDays = 0;
int   g_OffsetHours = 0;

// --- Unlocks --------------------------------------------------------------
bool g_UnlockAllMaps = false;         // WorldMapData.GetCollectedStars + CheatTool.openAllMap
int  g_StarCount = 999;
bool g_UnlockAllCostume = false;      // CostumeData.IsUnlockedColor
bool g_UnlockAllFeatures = false;     // FeatureUnlockedData.HasUnlocked
bool g_AllRarity = false;             // CheatTool.bypassSkillRarity
bool g_DevMode = false;               // CheatTool.viewID

// --- Diagnostics (shown in the menu footer) ------------------------------
bool g_HackToolReady = false;         // CheatTool instance resolved
int  g_HooksInstalled = 0;            // successful DobbyHook count
int  g_HooksSkipped = 0;              // offset == 0 / symbol not resolved
char g_StatusLine[192] = "waiting for libil2cpp.so ...";

// --- Offset layer health (Struct/Offsets.h) ------------------------------
int  g_OffsetResolved = 0;            // fields whose live offset came from il2cpp
int  g_OffsetDrift = 0;               // live offset != generated dump offset
int  g_OffsetFieldsChecked = 0;       // bool fields read back by the self check
int  g_OffsetFieldsBad = 0;           // fields that failed the byte check
int  g_OffsetWritesRefused = 0;       // writes refused because the offset looks wrong
