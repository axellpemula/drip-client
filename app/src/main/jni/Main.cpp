#include <cstring>
#include <jni.h>
#include <pthread.h>
#include <thread>
#include <cstdio>
#include <unistd.h>
#include <dlfcn.h>
#include <list>
#include <vector>
#include <fstream>
#include <iostream>
#include <fcntl.h>
#include <linux/ptrace.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <sys/system_properties.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <KittyMemory/KittyScanner.h>
#include <KittyMemory/KittyUtils.h>
#include "KittyMemory/KittyMemory.h"
#include "KittyMemory/MemoryPatch.h"
using namespace KittyMemory;
#include "oxorany/oxorany.h"
#include "Includes/obfuscate.h"
#include "Includes/Logger.h"
#include "Includes/Macros.h"
#include "Includes/Utils.h"
#include "xdl/xdl.h"
#include "curl/json.hpp"
#include "KhanhMods/fake_dlfcn.h"
#include "KhanhMods/Call_Me.h"       // ImGui + Call_ImGui.h + IL2CppSDK
#include "Struct/Class.h"
#include "Struct/Unity.h"
#include "Misc.h"
#include "zygisk.hpp"
#include "Hook.h"
#include "ConstructMenu.h"
#include "Jni_Stuff.h"
#include "Includes/hide.h"

// ---------------------------------------------------------------------------
// Drip Client :: Shadow Hunter: Lost World (com.eapublishing.dhsw.free)
//
// boot flow (kept from the original template on purpose):
//   wait for libil2cpp.so + libunity.so
//     -> Il2CppAttach()
//     -> hook the EGL / ANativeWindow / AConfiguration symbols (renderer + ui)
//     -> install the game hooks (Hook.h)
//     -> worker loop mirroring the menu onto the game's own CheatTool object
// ---------------------------------------------------------------------------

// Payload identity marker: the workflow greps the shipped libanogs.so for this
// string, so a stale library (e.g. the old jniLibs copy) can never be published.
__attribute__((used)) static const char kDripPayloadMarker[] = "DripClient/ShadowHunter/arm64-v8a/1.0";

JavaVM *jvm1 = nullptr;
jobject g_Activity = nullptr;

ProcMap _Libil2cpp, _Libunity;
bool g_IsGameReady = false;

// --------------------------------------------------------------------------
// Activity / application handle (used by the clipboard + hwid helpers)
// --------------------------------------------------------------------------
void ResolveGameActivity(JNIEnv *env) {
    if (g_Activity != nullptr) return;

    jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
    if (activityThreadClass != nullptr) {
        jmethodID currentActivityThread = env->GetStaticMethodID(
                activityThreadClass, "currentActivityThread", "()Landroid/app/ActivityThread;");
        if (currentActivityThread != nullptr) {
            jobject at = env->CallStaticObjectMethod(activityThreadClass, currentActivityThread);
            if (at != nullptr) {
                jmethodID getApplication = env->GetMethodID(
                        activityThreadClass, "getApplication", "()Landroid/app/Application;");
                if (getApplication != nullptr) {
                    jobject app = env->CallObjectMethod(at, getApplication);
                    if (app != nullptr) {
                        g_Activity = env->NewGlobalRef(app);
                        return;
                    }
                }
            }
        }
    }

    jclass unityPlayerClass = env->FindClass("com/unity3d/player/UnityPlayer");
    if (unityPlayerClass != nullptr) {
        jfieldID currentActivityField = env->GetStaticFieldID(
                unityPlayerClass, "currentActivity", "Landroid/app/Activity;");
        if (currentActivityField != nullptr) {
            jobject act = env->GetStaticObjectField(unityPlayerClass, currentActivityField);
            if (act != nullptr) g_Activity = env->NewGlobalRef(act);
        }
    }
}

// --------------------------------------------------------------------------
// Symbol resolution for the renderer hooks.
//
// The template used DobbySymbolResolver("/system/lib/libEGL.so", ...) which is
// the 32-bit path: on a 64-bit Unity player the resolved address belongs to a
// different library and the hook is never reached. We resolve through the
// already-loaded library first and only then fall back to the system paths
// (lib64 first on arm64).
// --------------------------------------------------------------------------
static void *DripResolveSymbol(const char *libName, const char *symbol) {
    void *handle = dlopen(libName, RTLD_NOW | RTLD_NOLOAD);
    if (handle == nullptr) handle = dlopen(libName, RTLD_NOW);
    if (handle != nullptr) {
        void *sym = dlsym(handle, symbol);
        if (sym != nullptr) return sym;
    }
    void *sym = dlsym(RTLD_DEFAULT, symbol);
    if (sym != nullptr) return sym;
#if defined(__aarch64__)
    sym = DobbySymbolResolver("/system/lib64/libEGL.so", symbol);
    if (sym != nullptr) return sym;
    sym = DobbySymbolResolver("/system/lib64/libandroid.so", symbol);
    if (sym != nullptr) return sym;
#endif
    sym = DobbySymbolResolver("/system/lib/libEGL.so", symbol);
    if (sym != nullptr) return sym;
    return DobbySymbolResolver("/system/lib/libandroid.so", symbol);
}

static void DripHookSymbol(const char *libName, const char *symbol,
                           dobby_dummy_func_t hookFn, dobby_dummy_func_t *origFn) {
    void *target = DripResolveSymbol(libName, symbol);
    if (target == nullptr) {
        LOGI("symbol not found: %s!", symbol);
        g_HooksSkipped++;
        return;
    }
    int rc = DobbyHook(target, hookFn, origFn);
    if (rc != 0) {
        LOGE("DobbyHook(%s) rc=%d", symbol, rc);
        g_HooksSkipped++;
        return;
    }
    LOGI("hooked %s @ %p", symbol, target);
    g_HooksInstalled++;
}

// --------------------------------------------------------------------------
// worker
// --------------------------------------------------------------------------
void *hack_thread(void *arg) {
    if (jvm1 != nullptr) {
        JNIEnv *env = nullptr;
        jvm1->AttachCurrentThread(&env, nullptr);
    }

    snprintf(g_StatusLine, sizeof(g_StatusLine), "waiting for libil2cpp.so ...");
    for (int i = 0; i < 120; ++i) {
        _Libil2cpp = KittyMemory::getLibraryBaseMap("libil2cpp.so");
        _Libunity = KittyMemory::getLibraryBaseMap("libunity.so");
        if (_Libil2cpp.isValid() && _Libunity.isValid()) break;
        sleep(1);
    }
    if (!_Libil2cpp.isValid()) {
        LOGE("libil2cpp.so never showed up - aborting");
        snprintf(g_StatusLine, sizeof(g_StatusLine), "libil2cpp.so not found");
        return nullptr;
    }
    snprintf(g_StatusLine, sizeof(g_StatusLine), "libil2cpp.so @ %p",
             (void *) _Libil2cpp.startAddress);
    LOGI("libil2cpp.so @ %p", (void *) _Libil2cpp.startAddress);

    sleep(3);   // give the runtime time to create the domain + first images

    Il2CppAttach();
    LOGI("Il2CppAttach done");

    // ---- renderer / ui hooks (ImGui surface + real screen metrics) -------
    DripHookSymbol("libEGL.so", "eglSwapBuffers", (dobby_dummy_func_t) _eglSwapBuffers1, (dobby_dummy_func_t *) &orig_eglSwapBuffers1);
    DripHookSymbol("libandroid.so", "ANativeWindow_getWidth", (dobby_dummy_func_t) _ANativeWindow_getWidth, (dobby_dummy_func_t *) &orig_ANativeWindow_getWidth);
    DripHookSymbol("libandroid.so", "ANativeWindow_getHeight", (dobby_dummy_func_t) _ANativeWindow_getHeight, (dobby_dummy_func_t *) &orig_ANativeWindow_getHeight);
    DripHookSymbol("libandroid.so", "AConfiguration_getDensity", (dobby_dummy_func_t) _AConfiguration_getDensity, (dobby_dummy_func_t *) &orig_AConfiguration_getDensity);

    // ---- game hooks ------------------------------------------------------
    DripInstallHooks();

    g_IsGameReady = true;
    snprintf(g_StatusLine, sizeof(g_StatusLine), "hooks: %d installed / %d skipped",
             g_HooksInstalled, g_HooksSkipped);

    // ---- runtime mirror of the menu onto the game's CheatTool object -----
    for (;;) {
        DripCheatSync();
        usleep(500 * 1000);
    }
}

__attribute__((constructor)) void lib_main() {
}

REGISTER_ZYGISK_MODULE(MyModule)
REGISTER_ZYGISK_COMPANION(companion_handler)

extern "C" {
JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    jvm1 = vm;
    JNIEnv *env;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_FALSE;
    }

    LOGI("payload %s", kDripPayloadMarker);

    ResolveGameActivity(env);

    pthread_t ptid;
    pthread_create(&ptid, nullptr, hack_thread, nullptr);

    return JNI_VERSION_1_6;
}

// jni.h declares JNI_OnUnload as `void`, so it cannot return JNI_OK here.
JNIEXPORT void JNICALL JNI_OnUnload(JavaVM *vm, void *reserved) {
    (void) vm;
    (void) reserved;
}
}
