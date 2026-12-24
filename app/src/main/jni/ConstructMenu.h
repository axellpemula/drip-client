#pragma once
#include <stdint.h>

extern bool AimSilent;
extern bool AimbotRage;
extern bool AimSilent2;
extern bool AimBotLegit;
extern bool SilentAim;
extern bool eName;
extern bool Grendeline;
extern bool SilentKill;
extern bool eDistance;
extern bool SpeedHack;
extern bool GhostH;
extern bool EspGrenade;
extern bool Unlock120fps;
extern bool test666;
extern bool AimbotShoulder1;
extern ImVec4 espColorLine;
extern ImVec4 espColorBox;
extern int DrawScale;
extern bool TaTuPlayer;
extern bool PullEnemy;

#include "IMAGE/Logo.h" // if you want to change logo go https://t.me/p_diddy77/147
#include "IMAGE/Logo2.h" // if you want to change logo go https://t.me/p_diddy77/147
#include "IMAGE/Settings.h" // don't delete me
#include "IMAGE/GhostLogo.h" // don't delete me
#include "IMAGE/TatuLogo.h" // don't delete me

int32_t (*orig_ANativeWindow_getWidth)(ANativeWindow* window);
int32_t _ANativeWindow_getWidth(ANativeWindow* window) {
    screenWidth = orig_ANativeWindow_getWidth(window);
    return orig_ANativeWindow_getWidth(window);
}

int32_t (*orig_ANativeWindow_getHeight)(ANativeWindow* window);
int32_t _ANativeWindow_getHeight(ANativeWindow* window) {
    screenHeight = orig_ANativeWindow_getHeight(window);
    return orig_ANativeWindow_getHeight(window);
}

int32_t (*orig_AConfiguration_getDensity)(ANativeWindow* config);
int32_t _AConfiguration_getDensity(ANativeWindow* config) {
    density = orig_AConfiguration_getDensity(config);
    return orig_AConfiguration_getDensity(config);
}

#if defined(__aarch64__) 
    #define RETURN "CO 03 5F D6"
    #define NOP "1F 20 03 D5"
    #define TRUE "20 00 80 D2 CO 03 5F D6"
    #define FALSE "00 00 80 D2 CO 03 5F D6"
    auto window_name = OBFUSCATE("Zeri");
#else
    #define RETURN "1E FF 2F E1"
    #define NOP "00 F0 20 E3"
    #define TRUE "01 00 A0 E3 1E FF 2F E1"
    #define FALSE "00 00 A0 E3 1E FF 2F E1"
    auto window_name = OBFUSCATE("Zerri");
#endif

#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <iostream>
#include <chrono>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <dlfcn.h>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <unistd.h>
#include "Munodz/Munodz.hpp"
#include "ImGui/stb_image.h"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#endif

using namespace std::this_thread;
using namespace std::chrono;
static std::vector<OWM::Notification> g_Notifications;

struct TextureInfo {
    ImTextureID textureId = nullptr;
    int w = 0;
    int h = 0;
};

void DrawImage(int x, int y, int w, int h, ImTextureID Texture) {
    ImGui::GetForegroundDrawList()->AddImage(Texture, ImVec2(x, y), ImVec2(x + w, y + h));
}

TextureInfo CreateTexture(const unsigned char* buf, int len) {
    TextureInfo image;
    int n = 0;
    unsigned char* image_data = stbi_load_from_memory(buf, len, &image.w, &image.h, &n, 4);
    if (!image_data) {
        return {};
    }

    GLuint image_texture;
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

    image.textureId = (ImTextureID)(intptr_t)image_texture;
    return image;
}

TextureInfo LogoTexture;
TextureInfo Logo2Texture; 
TextureInfo SettingsTexture;
TextureInfo GhostLogoTexture; 
TextureInfo TatuLogoTexture;

void InitTextures() {
    if (sizeof(Logo_data) > 0) {
        LogoTexture = CreateTexture(Logo_data, sizeof(Logo_data));
    }
    if (sizeof(Logo2_data) > 0) {
        Logo2Texture = CreateTexture(Logo2_data, sizeof(Logo2_data));
    }
    if (sizeof(Settings_data) > 0) {
        SettingsTexture = CreateTexture(Settings_data, sizeof(Settings_data));
    }
    if (sizeof(GhostLogo_data) > 0) {
        GhostLogoTexture = CreateTexture(GhostLogo_data, sizeof(GhostLogo_data));
    }
    if (sizeof(TatuLogo_data) > 0) {
        TatuLogoTexture = CreateTexture(TatuLogo_data, sizeof(TatuLogo_data));
    }
}

void write_file (std::string path,std::string str) {
  std::ofstream myfile;
  myfile.open (path);
  myfile << str;
  myfile.close();
}

std::string float_to_string (float value) {
    std::string str; 
    str = std::to_string(value);
    return str;
}

char string_to_char(std::string str) {
    std::string convert = str;
    int get_len = convert.length();
    char char_array[get_len + 1];
    strcpy(char_array, convert.c_str());
    for (int i = 0; i < get_len; i++)
    return char_array[i];
}

std::string int_to_string2(int num) {
     std::string str = to_string(num);
     return str;
}

std::string getCurrentTime() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d",
    ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
    return buffer;
}

void Concacvip1() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    InitTextures();
    KlelYuimimguivip1();
}

bool func_ghost = false;
bool Showghost = false;
bool M4A1 = false;
static bool ConstructWindows = false;
bool ShowMenu = false;
int TabMenu = 1;
static bool HideIcon;
bool itsmk = true; 

static bool IsMenuVisible = true;
static bool showSettings = false;
static bool showGhostFloat = false; 
static bool showTatuFloat = false;

bool showteleportbr = false;
bool showteleportcs = false;
bool showfastdash = false;

static bool isMenuCollapsed = false;

void DrawMenuornigaButton() {
    float s = ImGuiX::GScale;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f * s, 8.0f * s)); 
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f * s); 
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(0, 0)); 
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0)); 

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.98f)); 
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.25f)); 

    ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("##FloatingToggle", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) {
        
        ImGui::SetWindowFontScale(s * 0.85f); 

        float logoH = 45.0f * s; 
        float logoW = 45.0f * s; 
        
        ImVec2 pStart = ImGui::GetCursorScreenPos();
        
        if (Logo2Texture.textureId) {
            ImGui::Image(Logo2Texture.textureId, ImVec2(logoW, logoH));
        } else if (LogoTexture.textureId) {
            ImGui::Image(LogoTexture.textureId, ImVec2(logoW, logoH));
        } else {
            ImGui::Dummy(ImVec2(logoW, logoH)); 
        }
        
        float textHeight = ImGui::GetTextLineHeight();
        float centerY = pStart.y + (logoH / 2.0f) - (textHeight / 2.0f);

        float spacing = 15.0f * s;
        float currentX = pStart.x + logoW + spacing;

        ImGui::SetCursorScreenPos(ImVec2(currentX, centerY));
        ImGui::TextColored(ImVec4(0.835f, 0.0f, 0.976f, 1.0f), "DRIP"); // change your name here
        
        float dripWidth = ImGui::CalcTextSize("DRIP").x; // change your name here
        float spacingText = 5.0f * s; 
        float nextX = currentX + dripWidth + spacingText;

        ImGui::SetCursorScreenPos(ImVec2(nextX, centerY));
        ImGui::Text("CLIENT | APKMOD"); // change your name here

        ImGui::SetCursorScreenPos(ImVec2(pStart.x, pStart.y + logoH));
        
        if (ImGui::IsWindowHovered() && ImGui::IsMouseReleased(0) && !ImGui::IsMouseDragging(0)) {
            IsMenuVisible = !IsMenuVisible;
        }
    }
    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(5);
}

void DrawHitlerButton(const char* labelId, bool* state, float startX, float startY, ImTextureID customTex) {
    float s = ImGuiX::GScale;
    
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4.0f * s, 4.0f * s)); 
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 6.0f * s);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.05f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.2f));

    ImGui::SetNextWindowPos(ImVec2(startX, startY), ImGuiCond_FirstUseEver);

    if (ImGui::Begin(labelId, nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) {
        
        float size = 175.0f * s; 
        
        ImVec4 tintColor = *state ? ImVec4(0.2f, 1.0f, 0.2f, 1.0f) : ImVec4(1.0f, 0.2f, 0.2f, 1.0f);

        ImTextureID tex = customTex ? customTex : LogoTexture.textureId; 
        
        if (tex) {
            ImGui::Image(tex, ImVec2(size, size), ImVec2(0,0), ImVec2(1,1), tintColor);
        } else {
            ImGui::Dummy(ImVec2(size, size));
            ImGui::GetWindowDrawList()->AddRectFilled(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), 
                *state ? IM_COL32(50, 255, 50, 200) : IM_COL32(255, 50, 50, 200), 4.0f*s);
        }

        if (ImGui::IsWindowHovered() && ImGui::IsMouseReleased(0) && !ImGui::IsMouseDragging(0)) {
            *state = !(*state); 
        }
    }
    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(3);
}

void DrawMenuHeader() {}

void KlelYuim() {
    
    static int HitlerScaleIdx = 0; 
    const float HitlerScaleFactors[] = { 0.65f, 0.75f, 0.90f, 1.05f, 1.20f };
    const char* HitlerScaleItems[] = { "100%", "125%", "150%", "175%", "200%" };
    
    static bool wasInMatch = false;
    static bool isFirstRun = true;
    static float lastAppliedScale = 0.0f;
    
    void* matchPtr = Curent_Match();
    bool isInMatch = (matchPtr != nullptr);
    
    float baseScale = isInMatch ? 2.5f : 3.5f;
    float finalScale = baseScale * HitlerScaleFactors[HitlerScaleIdx];

    if (isFirstRun || isInMatch != wasInMatch || finalScale != lastAppliedScale) {
        ImGuiX::SetupDripStyle(finalScale); 
        wasInMatch = isInMatch;
        lastAppliedScale = finalScale;
        isFirstRun = false;
    }

    DrawESP(glWidth, glHeight);
    
    DrawMenuornigaButton();
    
    if (showGhostFloat) {
        DrawHitlerButton("##GhostFloat", &GhostH, 50, 150, GhostLogoTexture.textureId);
    }
    
    if (showTatuFloat) {
        DrawHitlerButton("##TatuPFloat", &TaTuPlayer, 50, 230, TatuLogoTexture.textureId);
    }

    if (itsmk && IsMenuVisible) {
        
        float windowW = 1150.0f * ImGuiX::GScale; 
        float windowH = 700.0f * ImGuiX::GScale; 
        
        ImGui::SetNextWindowSize(ImVec2(windowW, windowH), ImGuiCond_Always);
        
        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar;
        
        if (isMenuCollapsed) {
            windowFlags |= ImGuiWindowFlags_NoBackground;
        }

        if (ImGui::Begin("DripClientUI", &itsmk, windowFlags))
        {
            ImGui::SetWindowFontScale(ImGuiX::GScale);

            if (!isMenuCollapsed) {
                
                float topBarHeight = 100.0f * ImGuiX::GScale;
                float gapH = 8.0f * ImGuiX::GScale; 
                
                float logoWidth = topBarHeight * 1.5f; 
                
                ImGui::PushStyleColor(ImGuiCol_Border, DripCol::Border);
                ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0,0));
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0,0)); 
                
                ImGui::BeginChild("LogoBox", ImVec2(logoWidth, topBarHeight), true, ImGuiWindowFlags_NoScrollbar);
                {
                    if (LogoTexture.textureId) {
                        ImVec2 p = ImGui::GetWindowPos();
                        ImVec2 sz = ImGui::GetWindowSize();
                        float pad = 10.0f * ImGuiX::GScale;
                        float imgH = sz.y - (pad * 2);
                        float imgW = sz.x - (pad * 2); 
                        ImVec2 imgPos = ImVec2(p.x + pad, p.y + pad);
                        ImGui::GetWindowDrawList()->AddImage(LogoTexture.textureId, imgPos, ImVec2(imgPos.x + imgW, imgPos.y + imgH));
                    } else {
                        ImVec2 p = ImGui::GetWindowPos();
                        ImVec2 sz = ImGui::GetWindowSize();
                        ImVec2 center = ImVec2(p.x + sz.x/2, p.y + sz.y/2);
                        ImGui::GetWindowDrawList()->AddCircleFilled(center, sz.y * 0.35f, IM_COL32(110, 0, 255, 255));
                        ImGui::GetWindowDrawList()->AddText(ImVec2(center.x - 20, center.y - 10), IM_COL32(255,255,255,255), "IMG");
                    }
                }
                ImGui::EndChild();
                
                ImGui::SameLine(0, gapH);
                
                float navWidth = ImGui::GetContentRegionAvail().x;
                ImGui::BeginChild("NavBox", ImVec2(navWidth, topBarHeight), true, ImGuiWindowFlags_NoScrollbar);
                {
                    float btnWidth = 160.0f * ImGuiX::GScale;
                    float btnGap = 10.0f * ImGuiX::GScale;
                    
                    float padY = (ImGui::GetContentRegionAvail().y - (65.0f * ImGuiX::GScale)) / 2;
                    ImGui::SetCursorPosY(padY);
                    ImGui::SetCursorPosX(30.0f * ImGuiX::GScale); 
                    
                    if (ImGuiX::DripTab("Aimbot", activeTab == 0 && !showSettings, btnWidth)) { activeTab = 0; showSettings = false; }
                    ImGui::SameLine(0, btnGap);
                    if (ImGuiX::DripTab("Player", activeTab == 1 && !showSettings, btnWidth)) { activeTab = 1; showSettings = false; }
                    ImGui::SameLine(0, btnGap);
                    if (ImGuiX::DripTab("Vehicle", activeTab == 2 && !showSettings, btnWidth)) { activeTab = 2; showSettings = false; }
                    ImGui::SameLine(0, btnGap);
                    if (ImGuiX::DripTab("Draw", activeTab == 3 && !showSettings, btnWidth)) { activeTab = 3; showSettings = false; }
                    
                    float setH = 90.0f * ImGuiX::GScale;
                    float setW = setH * 1.5f; 
                    float setY = (topBarHeight - setH) / 2;
                    float rightMargin = 5.0f * ImGuiX::GScale; 
                    
                    ImGui::SameLine(ImGui::GetWindowWidth() - setW - rightMargin);
                    
                    ImTextureID setTex = (SettingsTexture.textureId) ? SettingsTexture.textureId : nullptr;
                    if (setTex) {
                        ImVec2 p = ImGui::GetWindowPos();
                        float startX = p.x + ImGui::GetWindowWidth() - setW - rightMargin;
                        float startY = p.y + setY;
                        ImGui::GetWindowDrawList()->AddImage(setTex, ImVec2(startX, startY), ImVec2(startX + setW, startY + setH));
                        
                        ImGui::SetCursorScreenPos(ImVec2(startX, startY));
                        if(ImGui::InvisibleButton("SettingsBtn", ImVec2(setW, setH))) {
                            showSettings = true;
                        }
                    } else {
                        ImGui::SetCursorScreenPos(ImVec2(ImGui::GetWindowWidth() - setW - rightMargin, setY));
                        if(ImGui::Button("SET", ImVec2(setW, setH))) showSettings = true;
                    }
                }
                ImGui::EndChild();
                
                ImGui::Dummy(ImVec2(0.0f, 5.0f * ImGuiX::GScale));

                ImGui::PopStyleVar(3); 
                
                ImGui::PushStyleColor(ImGuiCol_ChildBg, DripCol::BgSection);
                ImGui::BeginChild("ContentFrame", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
                {
                    ImGui::Indent(5.0f * ImGuiX::GScale);
                    ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x - (25.0f * ImGuiX::GScale));

                    ImGui::Dummy(ImVec2(0, 5.0f * ImGuiX::GScale));

                    if (showSettings) 
                    {
                        float leftW = 180.0f * ImGuiX::GScale;
                        
                        ImGui::BeginChild("SettingsLeft", ImVec2(leftW, 0), true);
                        {
                            ImGui::SetWindowFontScale(ImGuiX::GScale);
                            ImGuiX::DripSection("Settings");
                        }
                        ImGui::EndChild();
                        
                        ImGui::SameLine();
                        
                        ImGui::BeginChild("SettingsRight", ImVec2(0, 0), true);
                        {
                            ImGui::SetWindowFontScale(ImGuiX::GScale);
                            ImGuiX::DripSection("General");
                            ImGui::Dummy(ImVec2(0, 5.0f * ImGuiX::GScale));
                            
                            ImGuiX::DripCombo("Current Scale:", &HitlerScaleIdx, HitlerScaleItems, IM_ARRAYSIZE(HitlerScaleItems));
                        }
                        ImGui::EndChild();
                    }
                    else 
                    {
                        if (activeTab == 0)
                        {
                            ImGuiX::DripSection("Aimbot");
                            ImGuiX::DripCheckbox("Enable Functions", &Aimbot);
                            ImGuiX::DripCheckbox("Aimbot Legit", &AimBotLegit);
                            ImGuiX::DripCheckbox("Aimbot Rage", &AimbotRage); 
                            ImGuiX::DripCheckbox("Aimbot Shoulder", &AimbotShoulder1);
                            ImGuiX::DripCheckbox("Silent Aim", &SilentAim);
                            ImGuiX::DripCheckbox("Silent Kill", &SilentKill);
                            ImGuiX::DripCheckbox("Aim Magnetic", &PullEnemy);
                            ImGuiX::DripCombo("HS Config:", &AimTarget, aimPart, IM_ARRAYSIZE(aimPart));
                        }
                        else if (activeTab == 1)
                        {
                            ImGuiX::DripSection("Movement");
                            ImGuiX::DripCheckbox("Speed Player", &SpeedHack);
                            
                            ImGuiX::DripCheckbox("Ghost Player", &GhostH);
                            {
                                ImGui::SameLine();
                                float textW = ImGui::CalcTextSize("Ghost Player").x;
                                float startX = ImGui::GetWindowContentRegionMin().x + ImGui::GetWindowPos().x;
                                float btnX = startX + (52.0f * ImGuiX::GScale) + textW + (15.0f * ImGuiX::GScale);
                                
                                ImGui::SetCursorScreenPos(ImVec2(btnX, ImGui::GetCursorScreenPos().y)); 
                                
                                float btnW = 110.0f * ImGuiX::GScale; 
                                float btnH = 32.0f * ImGuiX::GScale;

                                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.6f, 0.0f, 0.8f, 1.0f)); 
                                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.1f, 0.9f, 1.0f)); 
                                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.5f, 0.0f, 0.7f, 1.0f)); 
                                
                                if (ImGui::Button(showGhostFloat ? "Hide" : "Show", ImVec2(btnW, btnH))) {
                                    showGhostFloat = !showGhostFloat;
                                }
                                ImGui::PopStyleColor(3);
                            }

                            ImGuiX::DripCheckbox("Tatu Player", &TaTuPlayer);
                            {
                                ImGui::SameLine();
                                float textW = ImGui::CalcTextSize("Tatu Player").x;
                                float startX = ImGui::GetWindowContentRegionMin().x + ImGui::GetWindowPos().x;
                                float btnX = startX + (52.0f * ImGuiX::GScale) + textW + (15.0f * ImGuiX::GScale);
                                
                                ImGui::SetCursorScreenPos(ImVec2(btnX, ImGui::GetCursorScreenPos().y)); 
                                
                                float btnW = 110.0f * ImGuiX::GScale;
                                float btnH = 32.0f * ImGuiX::GScale;
                                
                                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.6f, 0.0f, 0.8f, 1.0f)); 
                                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.1f, 0.9f, 1.0f)); 
                                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.5f, 0.0f, 0.7f, 1.0f)); 
                                
                                if (ImGui::Button(showTatuFloat ? "Hide" : "Show", ImVec2(btnW, btnH))) {
                                    showTatuFloat = !showTatuFloat;
                                }
                                ImGui::PopStyleColor(3);
                            }

                            ImGuiX::DripSection("Misc");
                            static bool isLockedfps = false;
                            if (Unlock120fps && !isLockedfps) { isLockedfps = true; }
                            ImGuiX::DripCheckbox("UnLock 120 FPS", &Unlock120fps);
                            if (isLockedfps) { Unlock120fps = true; }
                            ImGuiX::DripCheckbox("Reset Guest", &Guest);                            
                            ImGuiX::DripCheckbox("Fly Up", &FlyUpBR);
                            ImGuiX::DripSliderInt("Fly Height:", &flysaved.FlyBR, 0, 200);
                            ImGuiX::DripSliderInt("Fly Speed:", &flysaved.FlySpeedBR, 1, 100);
                        }
                        else if (activeTab == 2)
                        {
                            ImGuiX::DripSection("Vehicle");
                            ImGuiX::DripCheckbox("Test", &test666);                  
                        }                    
                        else if (activeTab == 3)
                        {           
                            ImGuiX::DripSection("Visuals");
                            ImGuiX::DripCheckbox("Draw Grenade Line", &EspGrenade);
                            ImGuiX::DripCheckbox("Draw Line", &aline);
                            
                            {
                                ImVec2 rMin = ImGui::GetItemRectMin();
                                float cpSize = 30.0f * ImGuiX::GScale;
                                float rightMargin = 30.0f * ImGuiX::GScale; 
                                float cpX = ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - cpSize - rightMargin;
                                float cpY = rMin.y + ((48.0f * ImGuiX::GScale - cpSize) / 2.0f); 
                                
                                ImVec2 oldCursor = ImGui::GetCursorScreenPos();
                                ImGui::SetCursorScreenPos(ImVec2(cpX, cpY));
                                ImGui::SetNextItemWidth(cpSize); 
                                ImGui::ColorEdit4("##LineColor", (float*)&espColorLine, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreview);
                                ImGui::SetCursorScreenPos(oldCursor);
                            }

                            ImGuiX::DripCheckbox("Draw Box", &box1);
                            {
                                ImVec2 rMin = ImGui::GetItemRectMin();
                                float cpSize = 30.0f * ImGuiX::GScale;
                                float rightMargin = 30.0f * ImGuiX::GScale; 
                                float cpX = ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - cpSize - rightMargin;
                                float cpY = rMin.y + ((48.0f * ImGuiX::GScale - cpSize) / 2.0f);
                                
                                ImVec2 oldCursor = ImGui::GetCursorScreenPos();
                                ImGui::SetCursorScreenPos(ImVec2(cpX, cpY));
                                ImGui::SetNextItemWidth(cpSize); 
                                ImGui::ColorEdit4("##BoxColor", (float*)&espColorBox, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreview);
                                ImGui::SetCursorScreenPos(oldCursor);
                            }

                            ImGuiX::DripCheckbox("Draw Healthbar", &health);
                            ImGuiX::DripCheckbox("Draw Name", &eName);
                            ImGuiX::DripCheckbox("Draw Distance", &eDistance);
                            ImGuiX::DripSliderInt("Draw Scale:", &DrawScale, 13, 50);
                            ImGuiX::DripCombo("Draw Pos:", &showline, line, IM_ARRAYSIZE(line));
                        }
                    }

                    ImGui::PopItemWidth();
                    ImGui::Unindent(5.0f * ImGuiX::GScale);
                }
                ImGui::EndChild();
                ImGui::PopStyleColor(2); 
                
            } else {
                if(ImGui::Button("OPEN MENU", ImVec2(150*ImGuiX::GScale, 40*ImGuiX::GScale))) {
                    isMenuCollapsed = false;
                }
            }
        }
        ImGui::End();
    }
}

enum TouchType {
    Direct = 0,
    Indirect = 1,
    Stylus = 2
};

struct Touch {
    int m_FingerId; 
    Vector2 m_Position; 
    Vector2 m_RawPosition; 
    Vector2 m_PositionDelta; 
    float m_TimeDelta; 
    int m_TapCount; 
    TouchPhase m_Phase; 
    TouchType m_Type; 
    float m_Pressure; 
    float m_maximumPossiblePressure; 
    float m_Radius; 
    float m_RadiusVariance; 
    float m_AltitudeAngle; 
    float m_AzimuthAngle;
};

std::vector<TouchPhase> touch_phases;
static bool should_clear_mouse_pos = false;
static ImVec2 touch_pos;

Touch (*old_GetTouch)(...);
Touch GetTouch(int index) {
    Touch touch = old_GetTouch(index);
    if (index == 0) {
        if (ImGui::GetCurrentContext() == nullptr) {
            return touch;
        }
        ImGuiIO* io = &ImGui::GetIO();
        touch_pos = ImVec2(touch.m_Position.X, io->DisplaySize.y - touch.m_Position.Y);
        TouchPhase currentPhase = touch.m_Phase;
        io->MousePos = touch_pos;
        switch (currentPhase) {
            case TouchPhase::Began:
            case TouchPhase::Ended:
            case TouchPhase::Canceled: {
                touch_phases.push_back(currentPhase);
                break;
            }
        }
    }
    return touch;
}

bool clearMousePos = true;

inline EGLBoolean (*orig_eglSwapBuffers1)(EGLDisplay dpy, EGLSurface surface);
inline EGLBoolean _eglSwapBuffers1(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);
    
    if (glWidth <= 0 || glHeight <= 0) {
        return eglSwapBuffers(dpy, surface);
    }
    
    if (!ConstructWindows) {
        Concacvip1();
        ImGuiX::SetupDripStyle(3.5f);
        ConstructWindows = true;
    }
    ImGuiIO &io = ImGui::GetIO();

    if (!touch_phases.empty()) {
        auto phase = touch_phases.front();
        switch (phase) {
            case TouchPhase::Began:
                io.MouseDown[0] = true;
                break;
            case TouchPhase::Ended:
            case TouchPhase::Canceled:
                io.MouseDown[0] = false;
                should_clear_mouse_pos = true;
                break;
        }
        touch_phases.erase(touch_phases.begin());
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
    ImGui::NewFrame();
    
    if (true) { 
        if (showteleportbr) {
            ImGui::SetNextWindowPos(ImVec2(300, 100), ImGuiCond_FirstUseEver); 
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5.0f, 5.0f));  
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(0.0f, 0.0f));  

            ImGui::Begin(OBFUSCATE("Teleport (BR)"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize); 
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                ImGui::PopStyleColor();
            }
            ImGui::End();
            ImGui::PopStyleColor(2); 
            ImGui::PopStyleVar(3);  
        }
        
        if (showteleportcs) {
            ImGui::SetNextWindowPos(ImVec2(300, 180), ImGuiCond_FirstUseEver); 
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5.0f, 5.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(0.0f, 0.0f));

            ImGui::Begin(OBFUSCATE("Teleport (CS)"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize); 
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                ImGui::PopStyleColor();
            }
            ImGui::End();
            ImGui::PopStyleColor(2);
            ImGui::PopStyleVar(3);  
        }
        
        if (showfastdash) {
                ImGui::SetNextWindowPos(ImVec2(300, 180), ImGuiCond_FirstUseEver); 
                
                ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                
                ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5.0f, 5.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(0.0f, 0.0f));

                ImGui::Begin(OBFUSCATE("fast dash"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize); 
                {
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
                    ImGui::PopStyleColor();
                }
                ImGui::End();
                
                ImGui::PopStyleColor(2);
                ImGui::PopStyleVar(3);  
                }
        
        KlelYuim();
    }

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return orig_eglSwapBuffers1(dpy, surface);
}
