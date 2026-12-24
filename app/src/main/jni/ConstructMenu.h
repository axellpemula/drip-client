#pragma once
// ---------------------------------------------------------------------------
// ConstructMenu.h - Drip Client :: Shadow Hunter: Lost World
//
// The window chrome, the scaling, the palette and the widget rhythm are the
// template's own (git show e05b5ae:app/src/main/jni/ConstructMenu.h):
//
//   floating launcher chip  -> 1150x700 window -> logo box + tab nav + gear
//   -> scrolling ContentFrame with DripSection / DripCheckbox rows
//
// Only the feature list inside the content frame is ours. The sizes below are
// the reference look: do not "improve" them per-screen, that is exactly what
// made the menu look broken before.
//
// The texture headers are the template's pictures, pre-shrunk to the size the
// menu actually draws them at (tools/shrink_images.py). Originals are 1-2 MB
// each and would add ~5 MB to libanogs.so for no visible gain.
// ---------------------------------------------------------------------------

#include <cmath>

#include "IMAGE/DripLogo.h"     // from IMAGE/Logo.h     (1536x1024 -> 256x171)
#include "IMAGE/DripLogo2.h"    // from IMAGE/Logo2.h    (736x731   -> 96x96)
#include "IMAGE/DripSettings.h" // from IMAGE/Settings.h (1536x1024 -> 160x107)

// stb_image's implementation already lives in ImGui/stb_image.cpp, so only the
// declarations are included here. Defining STB_IMAGE_IMPLEMENTATION in this
// header too would give duplicate symbols at link time.
#include "ImGui/stb_image.h"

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
// textures (template code path: stb_image -> GL texture, never freed)
// ---------------------------------------------------------------------------
struct TextureInfo {
    ImTextureID textureId = nullptr;
    int w = 0;
    int h = 0;
};

static TextureInfo CreateTexture(const unsigned char *buf, int len) {
    TextureInfo image;
    int n = 0;
    unsigned char *image_data = stbi_load_from_memory(buf, len, &image.w, &image.h, &n, 4);
    if (!image_data) return {};

    GLuint image_texture = 0;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.w, image.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);

    image.textureId = (ImTextureID) (intptr_t) image_texture;
    return image;
}

static TextureInfo LogoTexture;
static TextureInfo Logo2Texture;
static TextureInfo SettingsTexture;

static void InitTextures() {
    if (sizeof(DripLogo_data) > 0)     LogoTexture     = CreateTexture(DripLogo_data, sizeof(DripLogo_data));
    if (sizeof(DripLogo2_data) > 0)    Logo2Texture    = CreateTexture(DripLogo2_data, sizeof(DripLogo2_data));
    if (sizeof(DripSettings_data) > 0) SettingsTexture = CreateTexture(DripSettings_data, sizeof(DripSettings_data));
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
    InitTextures();
}

// ---------------------------------------------------------------------------
// menu state
// ---------------------------------------------------------------------------
enum DripTabId {
    DRIP_TAB_COMBAT = 0,
    DRIP_TAB_PLAYER,
    DRIP_TAB_PROGRESS,
    DRIP_TAB_UNLOCK,
    DRIP_TAB_COUNT
};

static int g_ActiveTab = DRIP_TAB_COMBAT;
static bool g_ShowSettings = false;
static bool g_MenuCollapsed = false;

// Template scale ladder (SetupDripStyle(3.5f * factor)). The template labelled
// these 100%..200% while GScale was 0.65..1.20, so the names never matched the
// size; they do here. Default 105% is the nearest step to GScale 1.0, which is
// the size the widget metrics in Call_ImGui.h were authored at.
static int g_ScaleIdx = 3;
static const float g_ScaleFactors[] = {0.65f, 0.75f, 0.90f, 1.05f, 1.20f};
static const char *g_ScaleItems[] = {"65%", "75%", "90%", "105%", "120%"};

static void DripResetAll() {
    g_GodMode = g_HighDamage = g_InstantWin = g_EnemyNoAttack = false;
    g_SkillNoCooldown = g_AttackSpeedUp = g_StatsScale = g_GameSpeed = false;
    g_LevelMax = g_SetPlaytime = g_UnlimitedKeys = g_TimeOffset = false;
    g_UnlockAllMaps = g_AllRarity = g_UnlockAllCostume = g_UnlockAllFeatures = false;
    g_DevMode = false;
    g_Unbanned = g_LevelMaxAll = g_CoreAllElements = g_UnlockAllCharacters = false;
    g_GachaReward = g_FreeUpgradeSpirit = g_FreeUpgradeSet = false;
    g_UnlimitedTickets = g_FreeOpals = false;
}

// ---------------------------------------------------------------------------
// tab bodies - the same rhythm as the template: section header, then rows
// ---------------------------------------------------------------------------
static void DripDrawCombat() {
    ImGuiX::DripSection("Combat");
    ImGuiX::DripCheckbox("God Mode", &g_GodMode);
    if (g_GodMode) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("HP Override:", &g_GodModeHp, 1000, 9999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("High Damage", &g_HighDamage);
    if (g_HighDamage) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Damage Value:", &g_DamageOverride, 1000, 9999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Instant Win", &g_InstantWin);
    ImGuiX::DripCheckbox("Enemies Cannot Attack", &g_EnemyNoAttack);
    ImGuiX::DripCheckbox("Skill No Cooldown", &g_SkillNoCooldown);

    ImGuiX::DripSection("Stats");
    ImGuiX::DripCheckbox("Attack Speed", &g_AttackSpeedUp);
    if (g_AttackSpeedUp) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Multiplier:", &g_AttackSpeedMul, 1.0f, 20.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Stats Scale", &g_StatsScale);
    if (g_StatsScale) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Multiplier:", &g_StatsScaleMul, 1.0f, 50.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("World");
    ImGuiX::DripCheckbox("Game Speed", &g_GameSpeed);
    if (g_GameSpeed) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Speed:", &g_GameSpeedMul, 0.2f, 10.0f, "x%.1f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
}

static void DripDrawPlayer() {
    ImGuiX::DripSection("Character");
    ImGuiX::DripCheckbox("Max Level (display)", &g_LevelMax);
    if (g_LevelMax) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Level:", &g_LevelMaxValue, 1, 999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Set Playtime", &g_SetPlaytime);
    if (g_SetPlaytime) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Minutes:", &g_PlaytimeMinutes, 0, 999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("Keys & Clock");
    ImGuiX::DripCheckbox("Unlimited Keys", &g_UnlimitedKeys);

    ImGuiX::DripCheckbox("Server Time Offset", &g_TimeOffset);
    if (g_TimeOffset) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Days:", &g_OffsetDays, -30, 30);
        ImGuiX::DripSliderInt("Hours:", &g_OffsetHours, -23, 23);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
}

static void DripDrawProgress() {
    ImGuiX::DripSection("Maps");
    ImGuiX::DripCheckbox("Unlock All Maps (3 stars)", &g_UnlockAllMaps);
    if (g_UnlockAllMaps) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Star Count:", &g_StarCount, 0, 9999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("Level & Upgrades");
    ImGuiX::DripCheckbox("Level Max (real, EXP override)", &g_LevelMaxAll);
    if (g_LevelMaxAll) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("EXP per Gain:", &g_LevelMaxAllExp, 1000, 99999999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }
    ImGuiX::DripCheckbox("Free Ascend/Evolve Spirit & AW", &g_FreeUpgradeSpirit);
    ImGuiX::DripCheckbox("Free Upgrade Set Weapon & Armor", &g_FreeUpgradeSet);

    ImGuiX::DripSection("Gacha");
    ImGuiX::DripCheckbox("All Rarities On Gacha", &g_AllRarity);
    ImGuiX::DripCheckbox("Change Reward With Gacha", &g_GachaReward);
    if (g_GachaReward) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSlider("Legendary Rate:", &g_GachaLegendaryRate, 0.0f, 1.0f, "%.2f");
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripCheckbox("Unlimited Tickets (gacha + fortune box)", &g_UnlimitedTickets);
    if (g_UnlimitedTickets) {
        ImGui::Indent(10.0f * ImGuiX::GScale);
        ImGuiX::DripSliderInt("Ticket Count:", &g_TicketCount, 1, 9999);
        ImGui::Unindent(10.0f * ImGuiX::GScale);
    }

    ImGuiX::DripSection("Shop");
    ImGuiX::DripCheckbox("Free Ancient Opals", &g_FreeOpals);
}

static void DripDrawUnlock() {
    ImGuiX::DripSection("Unlocks");
    ImGuiX::DripCheckbox("All Costume Colours", &g_UnlockAllCostume);
    ImGuiX::DripCheckbox("All Characters (free create)", &g_UnlockAllCharacters);
    ImGuiX::DripCheckbox("All Features", &g_UnlockAllFeatures);

    ImGuiX::DripSection("Account");
    ImGuiX::DripCheckbox("UnBanned Menu (no ban screen)", &g_Unbanned);
    ImGuiX::DripCheckbox("Core: Any Element Equippable", &g_CoreAllElements);

    ImGuiX::DripSection("Developer");
    ImGuiX::DripCheckbox("Developer Mode (show ids)", &g_DevMode);
}

// ---------------------------------------------------------------------------
// floating launcher chip (template: DrawMenuornigaButton)
// ---------------------------------------------------------------------------
static void DripDrawLauncher() {
    const float s = ImGuiX::GScale;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f * s, 8.0f * s));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f * s);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.98f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.25f));

    ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("##FloatingToggle", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_AlwaysAutoResize)) {

        ImGui::SetWindowFontScale(s * 0.85f);

        const float logoH = 45.0f * s;
        const float logoW = 45.0f * s;
        ImVec2 pStart = ImGui::GetCursorScreenPos();

        if (Logo2Texture.textureId) {
            ImGui::Image(Logo2Texture.textureId, ImVec2(logoW, logoH));
        } else if (LogoTexture.textureId) {
            ImGui::Image(LogoTexture.textureId, ImVec2(logoW, logoH));
        } else {
            ImGui::Dummy(ImVec2(logoW, logoH));
        }

        const float textHeight = ImGui::GetTextLineHeight();
        const float centerY = pStart.y + (logoH / 2.0f) - (textHeight / 2.0f);
        const float spacing = 15.0f * s;
        const float currentX = pStart.x + logoW + spacing;

        ImGui::SetCursorScreenPos(ImVec2(currentX, centerY));
        ImGui::TextColored(ImVec4(0.835f, 0.0f, 0.976f, 1.0f), "DRIP");

        const float dripWidth = ImGui::CalcTextSize("DRIP").x;
        const float nextX = currentX + dripWidth + (5.0f * s);

        ImGui::SetCursorScreenPos(ImVec2(nextX, centerY));
        ImGui::Text("CLIENT | APKMOD");

        ImGui::SetCursorScreenPos(ImVec2(pStart.x, pStart.y + logoH));

        if (ImGui::IsWindowHovered() && ImGui::IsMouseReleased(0) && !ImGui::IsMouseDragging(0)) {
            g_MenuOpen = !g_MenuOpen;
        }
    }
    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(5);
}

// ---------------------------------------------------------------------------
// settings page (template: SettingsLeft + SettingsRight)
// ---------------------------------------------------------------------------
static void DripDrawSettingsPage() {
    const float s = ImGuiX::GScale;
    const float leftW = 180.0f * s;

    ImGui::BeginChild("SettingsLeft", ImVec2(leftW, 0), true);
    {
        ImGui::SetWindowFontScale(s);
        ImGuiX::DripSection("Settings");
    }
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("SettingsRight", ImVec2(0, 0), true);
    {
        ImGui::SetWindowFontScale(s);
        ImGuiX::DripSection("General");
        ImGui::Dummy(ImVec2(0, 5.0f * s));

        ImGuiX::DripCombo("Current Scale:", &g_ScaleIdx, g_ScaleItems, IM_ARRAYSIZE(g_ScaleItems));

        ImGui::Dummy(ImVec2(0, 10.0f * s));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.6f, 0.0f, 0.8f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.1f, 0.9f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.5f, 0.0f, 0.7f, 1.0f));
        if (ImGui::Button("Reset All", ImVec2(160.0f * s, 40.0f * s))) DripResetAll();
        ImGui::SameLine(0, 12.0f * s);
        if (ImGui::Button("Collapse", ImVec2(160.0f * s, 40.0f * s))) {
            g_MenuCollapsed = true;
            g_ShowSettings = false;
        }
        ImGui::PopStyleColor(3);

        ImGuiX::DripSection("Feature Check");
        ImGui::PushStyleColor(ImGuiCol_Text, DripCol::TextGray);
        ImGui::TextWrapped("ok = hook installed / value applied. "
                           "no-hook = the method did not resolve (offset 0). "
                           "stuck = written but read back differently.");
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, 3.0f * s));
        for (int i = 0; i < g_FeatureRowCount; ++i) {
            const DripFeatureRow &row = g_FeatureRows[i];
            const char *label;
            ImVec4 color;
            switch (row.state) {
                case DRIP_FS_OK:     label = "ok";              color = ImVec4(0.35f, 1.0f, 0.45f, 1.0f); break;
                case DRIP_FS_NOHOOK: label = "no-hook";         color = ImVec4(1.0f, 0.36f, 0.36f, 1.0f); break;
                case DRIP_FS_STUCK:  label = "value stuck";     color = ImVec4(1.0f, 0.72f, 0.20f, 1.0f); break;
                default:             label = "off";             color = DripCol::TextGray; break;
            }
            ImGui::TextColored(color, "%s", label);
            ImGui::SameLine(110.0f * s);
            ImGui::TextUnformatted(row.name);
        }

        ImGuiX::DripSection("Runtime");
        ImGui::Text("CheatTool   : %s", g_HackToolReady ? "attached" : "pending");
        ImGui::Text("Hooks       : %d installed / %d skipped", g_HooksInstalled, g_HooksSkipped);
        ImGui::Text("Offsets     : %d live / %d drift", g_OffsetResolved, g_OffsetDrift);
        if (g_OffsetFieldsBad > 0) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.36f, 0.36f, 1.0f));
            ImGui::Text("Offset check: %d/%d fields failed, %d writes refused",
                        g_OffsetFieldsBad, g_OffsetFieldsChecked, g_OffsetWritesRefused);
            ImGui::PopStyleColor();
        } else if (g_OffsetFieldsChecked > 0) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.35f, 1.0f, 0.45f, 1.0f));
            ImGui::Text("Offset check: %d bool fields OK", g_OffsetFieldsChecked);
            ImGui::PopStyleColor();
        }
        ImGui::Text("il2cpp base : %p", (void *) _Libil2cpp.startAddress);
        ImGui::Text("Screen      : %d x %d", screenWidth, screenHeight);
        ImGui::PushStyleColor(ImGuiCol_Text, DripCol::TextGray);
        ImGui::TextWrapped("%s", g_StatusLine);
        ImGui::TextWrapped("Offsets come from the offset table only: "
                           "tools/mine.sh offsets regenerates it from the dump and "
                           "every read resolves through it.");
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
}

// ---------------------------------------------------------------------------
// main window - template shell, our features inside the content frame
// ---------------------------------------------------------------------------
static void DripDrawMainWindow() {
    const float s = ImGuiX::GScale;
    const float windowW = 1150.0f * s;
    const float windowH = 700.0f * s;

    ImGui::SetNextWindowSize(ImVec2(windowW, windowH), ImGuiCond_Always);

    ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                   ImGuiWindowFlags_NoScrollbar;
    if (g_MenuCollapsed) windowFlags |= ImGuiWindowFlags_NoBackground;

    if (ImGui::Begin("DripClientUI", nullptr, windowFlags)) {
        ImGui::SetWindowFontScale(s);

        if (!g_MenuCollapsed) {
            const float topBarHeight = 100.0f * s;
            const float gapH = 8.0f * s;
            const float logoWidth = topBarHeight * 1.5f;

            ImGui::PushStyleColor(ImGuiCol_Border, DripCol::Border);
            ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));

            // ---- logo box -------------------------------------------------
            ImGui::BeginChild("LogoBox", ImVec2(logoWidth, topBarHeight), true,
                              ImGuiWindowFlags_NoScrollbar);
            {
                if (LogoTexture.textureId) {
                    ImVec2 p = ImGui::GetWindowPos();
                    ImVec2 sz = ImGui::GetWindowSize();
                    float pad = 10.0f * s;
                    float imgH = sz.y - (pad * 2);
                    float imgW = sz.x - (pad * 2);
                    ImVec2 imgPos = ImVec2(p.x + pad, p.y + pad);
                    ImGui::GetWindowDrawList()->AddImage(LogoTexture.textureId, imgPos,
                                                         ImVec2(imgPos.x + imgW, imgPos.y + imgH));
                } else {
                    ImVec2 p = ImGui::GetWindowPos();
                    ImVec2 sz = ImGui::GetWindowSize();
                    ImVec2 center = ImVec2(p.x + sz.x / 2, p.y + sz.y / 2);
                    ImGui::GetWindowDrawList()->AddCircleFilled(center, sz.y * 0.35f,
                                                                IM_COL32(110, 0, 255, 255));
                    ImGui::GetWindowDrawList()->AddText(ImVec2(center.x - 20, center.y - 10),
                                                        IM_COL32(255, 255, 255, 255), "IMG");
                }
            }
            ImGui::EndChild();

            ImGui::SameLine(0, gapH);

            // ---- nav box --------------------------------------------------
            float navWidth = ImGui::GetContentRegionAvail().x;
            ImGui::BeginChild("NavBox", ImVec2(navWidth, topBarHeight), true,
                              ImGuiWindowFlags_NoScrollbar);
            {
                const float btnWidth = 160.0f * s;
                const float btnGap = 10.0f * s;

                float padY = (ImGui::GetContentRegionAvail().y - (65.0f * s)) / 2;
                ImGui::SetCursorPosY(padY);
                ImGui::SetCursorPosX(30.0f * s);

                if (ImGuiX::DripTab("Combat", g_ActiveTab == 0 && !g_ShowSettings, btnWidth)) {
                    g_ActiveTab = 0;
                    g_ShowSettings = false;
                }
                ImGui::SameLine(0, btnGap);
                if (ImGuiX::DripTab("Player", g_ActiveTab == 1 && !g_ShowSettings, btnWidth)) {
                    g_ActiveTab = 1;
                    g_ShowSettings = false;
                }
                ImGui::SameLine(0, btnGap);
                if (ImGuiX::DripTab("Progress", g_ActiveTab == 2 && !g_ShowSettings, btnWidth)) {
                    g_ActiveTab = 2;
                    g_ShowSettings = false;
                }
                ImGui::SameLine(0, btnGap);
                if (ImGuiX::DripTab("Unlock", g_ActiveTab == 3 && !g_ShowSettings, btnWidth)) {
                    g_ActiveTab = 3;
                    g_ShowSettings = false;
                }

                const float setH = 90.0f * s;
                const float setW = setH * 1.5f;
                const float setY = (topBarHeight - setH) / 2;
                const float rightMargin = 5.0f * s;

                ImGui::SameLine(ImGui::GetWindowWidth() - setW - rightMargin);

                if (SettingsTexture.textureId) {
                    ImVec2 p = ImGui::GetWindowPos();
                    float startX = p.x + ImGui::GetWindowWidth() - setW - rightMargin;
                    float startY = p.y + setY;
                    ImGui::GetWindowDrawList()->AddImage(SettingsTexture.textureId,
                                                         ImVec2(startX, startY),
                                                         ImVec2(startX + setW, startY + setH));

                    ImGui::SetCursorScreenPos(ImVec2(startX, startY));
                    if (ImGui::InvisibleButton("SettingsBtn", ImVec2(setW, setH))) {
                        g_ShowSettings = true;
                    }
                } else {
                    ImVec2 wp = ImGui::GetWindowPos();
                    ImGui::SetCursorScreenPos(ImVec2(wp.x + ImGui::GetWindowWidth() - setW - rightMargin,
                                                     wp.y + setY));
                    if (ImGui::Button("SET", ImVec2(setW, setH))) g_ShowSettings = true;
                }
            }
            ImGui::EndChild();

            ImGui::Dummy(ImVec2(0.0f, 5.0f * s));

            ImGui::PopStyleVar(3);

            // ---- content frame --------------------------------------------
            ImGui::PushStyleColor(ImGuiCol_ChildBg, DripCol::BgSection);
            ImGui::BeginChild("ContentFrame", ImVec2(0, 0), true,
                              ImGuiWindowFlags_AlwaysVerticalScrollbar);
            {
                ImGui::Indent(5.0f * s);
                ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x - (25.0f * s));

                ImGui::Dummy(ImVec2(0, 5.0f * s));

                if (g_ShowSettings) {
                    DripDrawSettingsPage();
                } else {
                    switch (g_ActiveTab) {
                        case DRIP_TAB_COMBAT:   DripDrawCombat();   break;
                        case DRIP_TAB_PLAYER:   DripDrawPlayer();   break;
                        case DRIP_TAB_PROGRESS: DripDrawProgress(); break;
                        case DRIP_TAB_UNLOCK:   DripDrawUnlock();   break;
                        default: break;
                    }
                }

                ImGui::PopItemWidth();
                ImGui::Unindent(5.0f * s);
            }
            ImGui::EndChild();
            ImGui::PopStyleColor(2);
        } else {
            const float s2 = ImGuiX::GScale;
            if (ImGui::Button("OPEN MENU", ImVec2(150.0f * s2, 40.0f * s2))) {
                g_MenuCollapsed = false;
            }
        }
    }
    ImGui::End();
}

// ---------------------------------------------------------------------------
// frame entry (called from the eglSwapBuffers hook, already inside NewFrame)
// ---------------------------------------------------------------------------
void KlelYuim() {
    static float lastAppliedScale = 0.0f;

    const float finalScale = 3.5f * g_ScaleFactors[g_ScaleIdx];
    if (finalScale != lastAppliedScale) {
        ImGuiX::SetupDripStyle(finalScale);
        lastAppliedScale = finalScale;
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
