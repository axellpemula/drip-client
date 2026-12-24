#pragma once
// ---------------------------------------------------------------------------
// ConstructMenu.h - Drip Client :: Shadow Hunter: Lost World
//
// One tab per category, every widget bound to the globals in Misc.h.
// The widget helpers (ImGuiX::DripCheckbox / DripSliderInt / DripTab /
// DripSection) come from ImGui/Call_ImGui.h.
// ---------------------------------------------------------------------------

#include <cmath>

// ---------------------------------------------------------------------------
// screen metrics captured by the ANativeWindow / AConfiguration hooks
// ---------------------------------------------------------------------------
int32_t (*orig_ANativeWindow_getWidth)(void *window) = nullptr;
int32_t _ANativeWindow_getWidth(void *window) {
    if (orig_ANativeWindow_getWidth == nullptr) return screenWidth;
    screenWidth = orig_ANativeWindow_getWidth(window);
    return screenWidth;
}

int32_t (*orig_ANativeWindow_getHeight)(void *window) = nullptr;
int32_t _ANativeWindow_getHeight(void *window) {
    if (orig_ANativeWindow_getHeight == nullptr) return screenHeight;
    screenHeight = orig_ANativeWindow_getHeight(window);
    return screenHeight;
}

int g_ScreenDensity = 0;
int32_t (*orig_AConfiguration_getDensity)(void *config) = nullptr;
int32_t _AConfiguration_getDensity(void *config) {
    if (orig_AConfiguration_getDensity == nullptr) return g_ScreenDensity;
    g_ScreenDensity = orig_AConfiguration_getDensity(config);
    return g_ScreenDensity;
}

// ---------------------------------------------------------------------------
// ImGui bootstrap
// ---------------------------------------------------------------------------
static bool ConstructWindows = false;

void Concacvip1() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    KlelYuimimguivip1();
}

// ---------------------------------------------------------------------------
// small layout helpers
// ---------------------------------------------------------------------------
static void DripLabel(const char *text) {
    ImGui::PushStyleColor(ImGuiCol_Text, DripCol::TextGray);
    ImGui::TextUnformatted(text);
    ImGui::PopStyleColor();
}

static void DripWarn(const char *text) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.36f, 0.36f, 1.0f));
    ImGui::TextUnformatted(text);
    ImGui::PopStyleColor();
}

// ---------------------------------------------------------------------------
// tabs
// ---------------------------------------------------------------------------
enum DripTabId {
    DRIP_TAB_COMBAT = 0,
    DRIP_TAB_PLAYER,
    DRIP_TAB_PROGRESSION,
    DRIP_TAB_UNLOCK,
    DRIP_TAB_INFO,
    DRIP_TAB_COUNT
};

static int g_ActiveTab = DRIP_TAB_COMBAT;

static void DripDrawCombat() {
    ImGuiX::DripSection("COMBAT");
    ImGuiX::DripCheckbox("God Mode (no damage taken)", &g_GodMode);
    if (g_GodMode) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Override HP", &g_GodModeHp, 1000, 9999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("High Damage (damage override)", &g_HighDamage);
    if (g_HighDamage) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Damage value", &g_DamageOverride, 1000, 9999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Instant Win (monsters die on spawn)", &g_InstantWin);
    ImGuiX::DripCheckbox("Enemies Cannot Attack", &g_EnemyNoAttack);
    ImGuiX::DripCheckbox("Skill No Cooldown", &g_SkillNoCooldown);

    ImGuiX::DripCheckbox("Attack Speed", &g_AttackSpeedUp);
    if (g_AttackSpeedUp) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Multiplier", &g_AttackSpeedMul, 1.0f, 20.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Stats Scale (all offensive stats)", &g_StatsScale);
    if (g_StatsScale) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Multiplier", &g_StatsScaleMul, 1.0f, 50.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("WORLD");
    ImGuiX::DripCheckbox("Game Speed", &g_GameSpeed);
    if (g_GameSpeed) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Speed", &g_GameSpeedMul, 0.2f, 10.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
}

static void DripDrawPlayer() {
    ImGuiX::DripSection("CHARACTER");
    ImGuiX::DripCheckbox("Max Level (display)", &g_LevelMax);
    if (g_LevelMax) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Level", &g_LevelMaxValue, 1, 999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Set Playtime", &g_SetPlaytime);
    if (g_SetPlaytime) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Minutes", &g_PlaytimeMinutes, 0, 999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("KEYS & CLOCK");
    ImGuiX::DripCheckbox("Unlimited Keys", &g_UnlimitedKeys);
    ImGuiX::DripCheckbox("Server Time Offset", &g_TimeOffset);
    if (g_TimeOffset) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Days", &g_OffsetDays, -30, 30);
        ImGuiX::DripSliderInt("Hours", &g_OffsetHours, -23, 23);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
}

static void DripDrawProgression() {
    ImGuiX::DripSection("MAPS");
    ImGuiX::DripCheckbox("Unlock All Maps (3 stars)", &g_UnlockAllMaps);
    if (g_UnlockAllMaps) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Star count", &g_StarCount, 0, 9999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
    DripLabel("Stars + the game's own openAllMap flag.");

    ImGuiX::DripSection("GACHA");
    ImGuiX::DripCheckbox("All Rarities On Gacha", &g_AllRarity);
    DripLabel("CheatTool.bypassSkillRarity (dump line 155108).");
    ImGuiX::DripCheckbox("Change Reward With Gacha", &g_GachaReward);
    if (g_GachaReward) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Legendary rate", &g_GachaLegendaryRate, 0.0f, 1.0f, "%.2f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
        DripLabel("bypassCheckRandomSeed 0xD6 + shopCardLegendaryRate 0x134 (client roll wins).");
    }

    ImGuiX::DripSection("LEVEL & UPGRADES");
    ImGuiX::DripCheckbox("Level Max (real, via EXP override)", &g_LevelMaxAll);
    if (g_LevelMaxAll) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("EXP per gain", &g_LevelMaxAllExp, 1000, 99999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
        DripLabel("CheatTool.expOverridingValue 0x4C (game's own exp override).");
    }
    ImGuiX::DripCheckbox("Free Ascend/Evolve - Spirit & Ancient Weapon", &g_FreeUpgradeSpirit);
    DripLabel("4x CheckEnoughMaterial -> true (dump lines 316588, 316795, 373539, 373858).");
    ImGuiX::DripCheckbox("Free Upgrade - Set Weapon & Armor", &g_FreeUpgradeSet);
    DripLabel("IsEnoughMaterialLevelUp + Ascend/EvolveEquipment CheckMaterial.");
}

static void DripDrawUnlock() {
    ImGuiX::DripSection("UNLOCKS");
    ImGuiX::DripCheckbox("Unlock All Costume Colours", &g_UnlockAllCostume);
    DripLabel("CostumeData.IsUnlockedColor -> true.");
    ImGuiX::DripCheckbox("Unlock All Characters (free create)", &g_UnlockAllCharacters);
    DripLabel("CharacterSelectionUtils.IsAvailableCreateFree -> true (dump line 295228).");
    ImGuiX::DripCheckbox("Unlock All Features", &g_UnlockAllFeatures);
    DripLabel("FeatureUnlockedData.HasUnlocked -> true.");

    ImGuiX::DripSection("ACCOUNT");
    ImGuiX::DripCheckbox("UnBanned Menu (no ban screen)", &g_Unbanned);
    DripLabel("ShowBannedPopupCmd / OnBannedByBlacklistCmd never execute.");
    ImGuiX::DripCheckbox("Core: any element equippable", &g_CoreAllElements);
    DripLabel("SphereUtils.IsValidElementToEquip -> true.");

    ImGuiX::DripSection("DEVELOPER");
    ImGuiX::DripCheckbox("Developer Mode (show ids)", &g_DevMode);
    DripLabel("CheatTool.viewID. The hack-detection flag is never touched.");
}

static void DripDrawInfo() {
    ImGuiX::DripSection("RUNTIME");
    bool hackTool = g_HackToolReady;
    ImGui::PushStyleColor(ImGuiCol_Text, hackTool ? ImVec4(0.35f, 1.0f, 0.45f, 1.0f)
                                                  : ImVec4(1.0f, 0.36f, 0.36f, 1.0f));
    ImGui::Text("CheatTool bridge : %s", hackTool ? "attached" : "not resolved yet");
    ImGui::PopStyleColor();
    ImGui::Text("Hooks            : %d installed / %d skipped", g_HooksInstalled, g_HooksSkipped);
    ImGui::Text("libil2cpp.so     : %p", (void *) _Libil2cpp.startAddress);
    ImGui::Text("screen           : %d x %d (density %d)", screenWidth, screenHeight, g_ScreenDensity);
    ImGui::Text("status           : %s", g_StatusLine);
    ImGui::PushStyleColor(ImGuiCol_Text, DripCol::TextGray);
    ImGui::TextWrapped("Every offset in this build comes from dump/dump_il2cpp.cs and is "
                       "re-checked by tools/mine.sh verify. A method that resolves to offset 0 "
                       "is skipped and printed as \"offset 0: <class>::<method>\" in logcat "
                       "(tag KhanhMods).");
    ImGui::PopStyleColor();

    ImGuiX::DripSection("GAME SPEED NOTE");
    ImGui::PushStyleColor(ImGuiCol_Text, DripCol::TextGray);
    ImGui::TextWrapped("Game speed multiplies what the game asks UnityEngine.Time for, so "
                       "pause (0.0) stays pause.");
    ImGui::PopStyleColor();
}

// ---------------------------------------------------------------------------
// floating launcher
// ---------------------------------------------------------------------------
static void DripDrawLauncher() {
    const float s = ImGuiX::GScale;
    ImGui::SetNextWindowPos(ImVec2(40, 120), ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18.0f * s, 10.0f * s));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f * s);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.97f));
    ImGui::PushStyleColor(ImGuiCol_Border, DripCol::Accent);

    if (ImGui::Begin("##DripLauncher", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::SetWindowFontScale(s * 0.85f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.835f, 0.0f, 0.976f, 1.0f));
        ImGui::TextUnformatted("DRIP");
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::TextUnformatted("| SHADOW HUNTER");

        if (ImGui::IsWindowHovered() && ImGui::IsMouseReleased(0) && !ImGui::IsMouseDragging(0)) {
            g_MenuOpen = !g_MenuOpen;
        }
    }
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
}

// ---------------------------------------------------------------------------
// main window
// ---------------------------------------------------------------------------
static void DripDrawMainWindow() {
    const float s = ImGuiX::GScale;
    ImGuiIO &io = ImGui::GetIO();

    float winW = 980.0f * s;
    float winH = 620.0f * s;
    if (winW > io.DisplaySize.x) winW = io.DisplaySize.x;
    if (winH > io.DisplaySize.y) winH = io.DisplaySize.y;
    ImGui::SetNextWindowPos(ImVec2((io.DisplaySize.x - winW) * 0.5f, (io.DisplaySize.y - winH) * 0.5f),
                            ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(winW, winH), ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 14.0f * s);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14.0f * s, 14.0f * s));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, DripCol::BgDark);
    ImGui::PushStyleColor(ImGuiCol_Border, DripCol::Border);

    if (ImGui::Begin("##DripMain", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoScrollWithMouse)) {
        ImGui::SetWindowFontScale(s * 0.72f);

        // header
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.835f, 0.0f, 0.976f, 1.0f));
        ImGui::TextUnformatted("DRIP CLIENT");
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::TextUnformatted("v1.0  |  Shadow Hunter: Lost World");
        ImGui::SameLine(ImGui::GetWindowWidth() - 120.0f * s);
        if (ImGui::Button("RESET", ImVec2(70.0f * s, 26.0f * s))) {
            g_GodMode = g_HighDamage = g_InstantWin = g_EnemyNoAttack = false;
            g_SkillNoCooldown = g_AttackSpeedUp = g_StatsScale = g_GameSpeed = false;
            g_LevelMax = g_SetPlaytime = g_UnlimitedKeys = g_TimeOffset = false;
            g_UnlockAllMaps = g_AllRarity = g_UnlockAllCostume = g_UnlockAllFeatures = false;
            g_DevMode = false;
            g_Unbanned = g_LevelMaxAll = g_CoreAllElements = g_UnlockAllCharacters = false;
            g_GachaReward = g_FreeUpgradeSpirit = g_FreeUpgradeSet = false;
        }
        ImGui::Dummy(ImVec2(0.0f, 4.0f * s));

        static const char *tabLabels[DRIP_TAB_COUNT] = {
                "COMBAT", "PLAYER", "PROGRESSION", "UNLOCK", "INFO"
        };

        // left tab strip
        ImGui::BeginChild("##DripTabs", ImVec2(190.0f * s, 0), true);
        for (int i = 0; i < DRIP_TAB_COUNT; ++i) {
            if (ImGuiX::DripTab(tabLabels[i], g_ActiveTab == i, 1.0f)) g_ActiveTab = i;
            ImGui::Dummy(ImVec2(0.0f, 4.0f * s));
        }
        ImGui::EndChild();

        ImGui::SameLine();

        // right content
        ImGui::BeginChild("##DripContent", ImVec2(0, 0), false);
        switch (g_ActiveTab) {
            case DRIP_TAB_COMBAT:      DripDrawCombat();      break;
            case DRIP_TAB_PLAYER:      DripDrawPlayer();      break;
            case DRIP_TAB_PROGRESSION: DripDrawProgression(); break;
            case DRIP_TAB_UNLOCK:      DripDrawUnlock();      break;
            case DRIP_TAB_INFO:        DripDrawInfo();        break;
            default: break;
        }
        ImGui::EndChild();
    }
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
}

// ---------------------------------------------------------------------------
// frame entry (called from the eglSwapBuffers hook, already inside NewFrame)
// ---------------------------------------------------------------------------
void KlelYuim() {
    static int lastScaleIdx = -1;
    static const float scaleSteps[] = {0.55f, 0.70f, 0.85f, 1.00f, 1.15f};
    static int scaleIdx = 3;

    if (lastScaleIdx != scaleIdx) {
        ImGuiX::SetupDripStyle(3.5f * scaleSteps[scaleIdx]);
        lastScaleIdx = scaleIdx;
    }

    DripDrawLauncher();
    if (g_MenuOpen) DripDrawMainWindow();
}

// ---------------------------------------------------------------------------
// eglSwapBuffers hook - ImGui frame + menu
// ---------------------------------------------------------------------------
inline EGLBoolean (*orig_eglSwapBuffers1)(EGLDisplay dpy, EGLSurface surface) = nullptr;
inline EGLBoolean _eglSwapBuffers1(EGLDisplay dpy, EGLSurface surface) {
    if (orig_eglSwapBuffers1 == nullptr) return eglSwapBuffers(dpy, surface);

    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);

    if (glWidth <= 0 || glHeight <= 0) {
        return orig_eglSwapBuffers1(dpy, surface);
    }

    if (!ConstructWindows) {
        Concacvip1();
        ConstructWindows = true;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight);

    ImGuiIO &io = ImGui::GetIO();

    // touch feed (Unity gives bottom-left origin, ImGui wants top-left)
    int phase = g_TouchPhase;
    if (phase >= 0) {
        io.MousePos = ImVec2(g_TouchX, io.DisplaySize.y - g_TouchY);
        switch (phase) {
            case DRIP_TOUCH_BEGAN:
            case DRIP_TOUCH_MOVED:
            case DRIP_TOUCH_STATIONARY:
                io.MouseDown[0] = true;
                break;
            case DRIP_TOUCH_ENDED:
            case DRIP_TOUCH_CANCELED:
            default:
                io.MouseDown[0] = false;
                break;
        }
        g_TouchPhase = -1;
    }

    ImGui::NewFrame();
    KlelYuim();
    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    return orig_eglSwapBuffers1(dpy, surface);
}
