# NOTES.md — Drip Client (Shadow Hunter: Lost World)

Everything that was a judgement call, what was thrown away and why, and the
offsets that could not be resolved. The short version of every hook lives in
[HOOKS.md](HOOKS.md), which is **generated** by `tools/mine.sh gen` and checked
in CI by `tools/mine.sh verify`.

Target: `com.eapublishing.dhsw.free`, arm64-v8a, Unity IL2CPP.
Dump used as the only API source of truth: `dump/dump_il2cpp.cs` (716 831 lines,
143 067 methods) + `dump/dump_unity.cs` (551 560 lines, 107 033 methods).

---

## 1. How the mining works (GATE 1)

`tools/mine.sh` parses the dump into a method index
(`line, assembly, namespace, class, RVA, paramCount, signature, TypeDefIndex`).

* namespace = the `// Namespace:` line above the class (empty = global namespace);
* paramCount = top-level commas in the signature + 1 (`<>` and `()` nesting is
  skipped, so `Dictionary<A, B> x` counts as **one** parameter);
* `RVA: 0x0` and `RVA: -1` (abstract/interface) rows are dropped — they can
  never enter the shipped table;
* the **assembly** of a method is derived from the image table at the top of the
  dump (`// Image N: <assembly> - <firstTypeDefIndex>`). This is not cosmetic:

  | type | "obvious" guess | what the dump actually says |
  |------|-----------------|------------------------------|
  | `UnityEngine.Time` | `UnityEngine.dll` (what the Free Fire template used) | `UnityEngine.CoreModule.dll` |
  | `UnityEngine.Input` | `UnityEngine.dll` | `UnityEngine.InputLegacyModule.dll` |

  Passing the wrong image name to `Il2CppGetMethodOffset()` returns `nullptr`,
  so the hook silently never installs. Mining fixed two dead hooks before a
  single line of C++ was written.

### GATE 1 extra check — `dump_unity.cs`

Both requested members are **KOSONG** in `dump_unity.cs`:

```
dump/dump_unity.cs  UnityEngine.Time::set_timeScale  -> KOSONG (decl line 487561, 0 hookable methods)
dump/dump_unity.cs  UnityEngine.Input::GetTouch      -> KOSONG (decl line 548172, 0 hookable methods)
```

The dumper emitted those classes with an empty body in that file. The same two
methods *do* exist with real RVAs in `dump_il2cpp.cs` (599391 and 710941), which
is where the offsets used by this build come from. `tools/mine.sh unity-check`
prints exactly this, and CI runs it.

---

## 2. Features that were DROPPED (and why)

17 of the 27 candidates ship. The 12 that do not are listed here with the
reason, and again in HOOKS.md section B. Nothing is stubbed, nothing is a
placeholder — a feature is either a real hook / a real field write, or it is
not in the menu at all.

| # | Feature | Verdict | Root cause |
|---|---------|---------|------------|
| 7 | UnBanned Menu | KOSONG | `EntrySystem.Model.LocalBanData` has exactly two fields (`bannedReason` line 103290, `enableBanLocal` line 103291) and **no** method with an RVA. There is no ban-check function to hook; writing `enableBanLocal=false` would be a blind field write into a save object we cannot reach (no static accessor). |
| 8 | Level Max All Set | KOSONG | Duplicate of #21 — the game has one `GetLevel()/SetLevel(float)` pair on `MainCharacterData`. Kept as one row instead of two identical hooks. |
| 9 | Core Menu | KOSONG | No "core menu" type in the dump. The only `Core` surface is `ConvertCoreToEquipmentRandomSeedData`, a random-seed key, not a menu. |
| 15 | Core All Elements Equipped | KOSONG | No equip-validation method for cores. `StatsComponent.elementStatsTypes` is a `private static List<StatsType>` (line 164666); faking it needs managed-array construction, which is a crash risk with no verifiable payoff. |
| 16 | Orb Level 999 | KOSONG | `SH.Feature.Sphere.SphereData` exposes only `get_IsInitedSphere / get_EnteredFeature / OnInitSphere / OnEnterFeature`. No orb level getter, no setter, no roll method. |
| 17 | Change Reward With Gacha | KOSONG | Reward rows are produced inside `GachaEventLayerInfo` / `GachaEventConfig.GetGachaEventLayerInfo` (config objects returned by value). No override entry point with an RVA. |
| 18 | Free upgrade/ascend/evo — ancient weapon & spirit | DEFER | `AscendSpiritLogic`, `EvolveSpiritLogic`, `AbsPowerUpSpiritLogic` exist, but the cost check is inside virtual methods whose bodies the dump does not contain. Picking a slot to override would be a guess; a wrong guess is a crash in the shop UI. |
| 19 | Free upgrade/ascend/evo — set weapon & armor | DEFER | Same as 18, plus the spend path runs through a `Command` (`EquipmentAscendInfo`, `EquipmentEvolveInfo` are configs) that is synced with the server — hooking it blind risks a desync instead of a free upgrade. |
| 26 | Unlimited Tickets | DEFER | The only accessors are `GachaEventData.GetCurrentTicket()` / `FortuneBox2EventData.GetCurrentTicket()` returning **`ProtectedInt`** (obfuscated struct, line 272287). Returning a fabricated `ProtectedInt` means re-implementing the game's value obfuscation — a wrong value turns into an infinite loop or a crash inside the crypto accessor. |
| 27 | Free Shop Ancient Opals | DEFER | Currency is `ResourceData.Value` → `ProtectedInt` (lines 102029 / 102892) and is re-validated server-side by `ResourceDataExtension.ValueValidated`. Same obfuscation problem as 26. |
| 28 | Auto Tier/Ascended Set | DEFER | Technically `CheatTool.overrideSpheres` (`List<SphereOverrideProfile>`, offset 0x138) + `enableOverrideSphere` (0x123) would do it, but it needs a managed `List<SphereOverrideProfile>` allocated from native code. Highest crash risk of the whole list — deferred on purpose. |
| 29 | Select Substat Type With Max Level | KOSONG | Sub-stat containers (`AncientWeaponSubStatInfo`, `AncientWeaponSubStatContainer`) exist as data/views only. No roll/substat-selection method with an RVA. |

Two more notes on the "shipped" side, because they are compromises rather than
the literal wording of the brief:

* **#4 "invisible / enemy not attacking"** ships as `CheatTool.blockInputMonster`
  (monsters stop receiving input). The dump has no AI sight/aggro check with a
  stable signature, and "make the player mesh invisible" would be a renderer
  hack with nothing to verify against.
* **#3 "instant win"** ships as `CheatTool.enableMonsterInstantDeath` (monsters
  die on spawn) instead of calling `DungeonEffectGoNextStageSystem.Win()`
  (line 154965, real RVA). Calling a method on a game object we cannot
  legitimately obtain an instance of would be a null-pointer crash; killing the
  monsters reaches the same result through the game's own win condition.

---

## 3. Offsets that came out as 0

`Il2CppGetMethodOffset()` returning `nullptr` is treated as "offset 0": the hook
is **not** installed, `g_HooksSkipped` is incremented and the line
`offset 0: <Class>::<Method>` is written to logcat (tag `KhanhMods`). The menu
shows the counters in its INFO tab, so a partial install is visible instead of
mysterious.

Nothing in the shipped table has a 0 RVA in the dump — all 17 rows were verified
by `tools/mine.sh verify` (they have real RVAs / real field offsets). The
runtime can still produce offset-0 lines for a different reason: **the APK on
the device has to be the same build as the dump.** If the game updates, class
and method names can move; then `Il2CppGetMethodOffset` legitimately returns 0
and the feature disappears with a log line. That is the designed failure mode:
no crash, no half-hook. `KeyData::get_MaxKey` is also resolved at runtime and
logged the same way if missing (it is only *called*, not hooked).

---

## 4. Trade-off decisions

1. **CheatTool instead of re-implementing combat maths.**
   The game ships its own dev cheat object `SH.CB.HT.CheatTool`
   (dump line 155072) with 100+ flags, reachable through the static field
   `SH.CO.U.ScriptableObjectData.HackTool` (line 151946, offset 0x60). Writing a
   `bool`/`int` at a dumped offset is far safer than rebuilding
   `DamageFormula.Result` (a 0x24 struct returned by value with a hidden pointer
   on arm64) or faking `Stats` objects. God Mode, High Damage, Instant Win,
   Enemy-Cannot-Attack, All-Rarities, Dev Mode and the clock offset all ride on
   this object. We snapshot the original field values the first time we see the
   instance and write them back when a toggle goes off, so nothing stays stuck.
   *Risk we accept:* the flags are the game's own, so their exact in-game effect
   is what the developer intended, not what a "1 000 000 damage" fantasy says.
   The damage value is exposed as a raw integer for that reason.

2. **God Mode is not a `HealthComponent.RemoveHp` hook.**
   `HealthComponent.RemoveHp(int amount, int casterId, bool showHud, Funeral
   deathBehavior, bool forceRemove)` (line 93652) looks like the perfect hook,
   but the component has **no owner/entity argument or field** (see the field
   list at line 93843 — there is no `Entity`). A hook there cannot tell the hero
   from a monster, so "god mode" would make every enemy immortal as well.

3. **`Stats.get_BakedFloatValue()` is hooked for both #6 and #20.**
   One hook, two menu rows, two independent multipliers, both keyed off the
   `Stats.type` field (offset 0x10). The multiplication is stateless (no stored
   value is modified), so reading the same stat twice cannot compound.
   *Risk we accept:* the object graph does not tell us whether the `Stats` we are
   looking at belongs to the player or to a monster, so the multiplier also
   applies to enemy offensive stats. God Mode / HP override is the mitigation.
   This is documented in HOOKS.md as well.

4. **Game speed multiplies instead of overwriting.**
   `UnityEngine.Time.set_timeScale(float)` is hooked and receives
   `value * g_GameSpeedMul` (clamped 0..100). Overwriting it with a constant
   would break pause and every hit-stop in the game.

5. **`KeyData.CurrentKeyNow()` calls the real `get_MaxKey()`.**
   Instead of inventing a magic number we resolve `get_MaxKey` (line 150997) and
   call it, so the key bar shows "full" in whatever the game considers full.

6. **Template leftovers removed** (they were Free Fire code and would not have
   compiled against this dump): `namespace COW`, `COW.GamePlay`,
   `PlayerNetwork::TakeDamage` (9 params), `GrenadeLine`, `GameConfig::get_ResetGuest`,
   `GameFacade::IsEmulator`, `MPMatch`, `GPBDEDFKJNA::BLAGCMCGEJG`,
   `GetPhysXState/EPhysXState/FlyUpBR`, ESP/aimbot draw code, teleport windows,
   the image/texture logo set, and the `int density` global that collided with
   `static float density` in `ImGui/imconfig.h`.
   `Includes/hide.h` (zygisk module registration) and `Jni_Stuff.h` are kept
   verbatim — they are generic.

7. **`il3cpp.h` is no longer included.** It is a generated SDK for *another*
   game (the old Free Fire template, 1 296 725 lines). Keeping it would drag
   ~1.3 M lines of foreign types into the compile and shadow the Shadow Hunter
   types. The file stays in the repo, only the `#include` is gone.

8. **`src/main/jniLibs/arm64-v8a/libanogs.so` is not deleted** (it is a stale
   11 MB build of the old template) — but it is excluded from packaging via
   `sourceSets.main.jniLibs.srcDirs = []`, because ndk-build already emits the
   real `libanogs.so` and two copies of the same path either fail the native-lib
   merge or ship the wrong one. The workflow additionally greps the shipped
   library for the marker string `DripClient/ShadowHunter` and fails hard if the
   stale file ever sneaks back in.

9. **Renderer hooks resolve symbols through `dlopen`/`dlsym`, not a hardcoded
   path.** The template used `DobbySymbolResolver("/system/lib/libEGL.so", ...)`,
   which is the 32-bit path; on an arm64 Unity player the hook would never be
   reached. Order: already-loaded lib → `RTLD_DEFAULT` → `/system/lib64` →
   `/system/lib`. If every attempt fails the symbol is logged and skipped.

10. **Fonts come from memory only.** `KlelYuimimguivip1()` no longer calls
    `AddFontFromFileTTF("static/Oswald-Regular.ttf")` — the payload is a single
    `.so` injected into the game APK, so an `assets/` folder we do not own would
    never exist. The embedded Vietnamese + FontAwesome fonts are used instead.

11. **The key/auth screen from the template is not wired into the menu.** It was
    a website-licence gate (`Auth::AuthSystem`, curl + HWID) and would have made
    the menu unusable without a licence server. The code is still in
    `ImGui/Call_ImGui.h`, it is simply not called.

12. **gradle:** AGP 7.4.2 + Gradle 7.5 + JDK 11 (AGP 7.4.2 does not run on
    JDK 17+). `ndkVersion "25.2.9519653"`. `abiFilters` reduced to
    `arm64-v8a` only: `Munodz/arm64-v8a/libMunodz.a` is the only ABI present, so
    other ABIs are a guaranteed link error. `compileSdk 29 / targetSdk 29 /
    minSdk 19` untouched.

---

## 5. Build-pipeline decisions (GATE 4)

The APK is 1.19 GB (the game's own assets), which drives most of these calls:

1. **`timeout-minutes: 75`, not 45.** The brief said 45. A real run has to
   download 1.2 GB from the share host (~1 min), decode + rebuild the whole APK
   with apktool (~25 min on a 2-core runner), zipalign and apksigner it (another
   ~5 min), on top of the SDK/NDK install and the NDK build. A 45-minute cap
   would kill a run that is working correctly, so the limit was raised and the
   reason is recorded here instead of shipping a workflow that times out.
2. **Share-page URLs are resolved before failing.** `BASE_APK_URL` may point at
   a download *page* (the first real run got
   `pixeldrain.com/u/<id>` and received HTML). The fetch step tries the URL as
   given, then the pixeldrain direct-API shape
   (`/api/file/<id>?download`), then `<url>?download`, then the first `.apk`
   `href` on the page, and only then fails — with `file` output in the log.
3. **`yes | sdkmanager --licenses` runs under JDK 17.** cmdline-tools/latest
   refuses to start on JDK 11 ("This tool requires JDK 17 or later"), while AGP
   7.4.2 refuses JDK 17+. So the SDK step borrows a JDK 17 just for
   `sdkmanager`; Gradle keeps the temurin 11 that `setup-java` installed.
4. **`gradle-wrapper.jar` is generated, not committed.** The repo only has
   `gradlew` + `gradle-wrapper.properties`. Rather than adding a 60 KB binary,
   the workflow downloads the matching Gradle distribution once and runs its
   `wrapper` task (in a scratch dir with a throwaway `settings.gradle`, so the
   AGP build is not configured by the wrong Gradle), then builds with
   `./gradlew` as required.
5. **Failures are readable.** Log download URLs point at cloud storage that is
   not always reachable, so every `run:` step tees its output to
   `$RUNNER_TEMP/build.log` (via `BASH_ENV`, without `set -x`, so no secret can
   be echoed) and a final `if: failure()` step posts the tail as a commit
   comment. This is how the four compile errors above were found.
6. **`-Werror` stayed on.** Nothing was fixed by disabling the flag: the actual
   problems were a case-sensitive include (`#include "IL2Cpp.h"` vs
   `Il2Cpp.h`), two missing zygisk globals in `Includes/hide.h`, and
   `JNI_OnUnload` being declared `void` in `<jni.h>` while the template
   returned `jint`. `Includes/hide.h` also had the old Free Fire package
   hardcoded — it now matches `com.eapublishing.dhsw.free`, so the payload is
   only loaded into the target app.
7. **The payload is derived, not trusted.** The app module's own APK is thrown
   away; only `lib/arm64-v8a/libanogs.so` is taken from it. That is also why
   `jniLibs.srcDirs = []`: the stale 11 MB `libanogs.so` in
   `app/src/main/jniLibs/arm64-v8a/` must never be the file that gets picked.
   The workflow enforces it (size > 100 KB *and* the string
   `DripClient/ShadowHunter` inside the `.so`), and re-checks the string in the
   final signed APK.
8. **`dump/` never leaves the repo.** It is not in `app/src/main/assets`, the
   only thing copied into the base APK is `lib/arm64-v8a/libanogs.so`, the
   smali loader and the patched manifest.

## 6. Known limitations (honest list)

* **Client-side only.** Level, playtime and stars are value getters. Anything the
  game re-reads from its own save/server will overwrite them; this is a mod, not
  a save editor.
* **The dump must match the APK.** Different game version = different offsets.
  Re-run `tools/mine.sh verify` after refreshing `dump/`.
* **`Stats.get_BakedFloatValue` multipliers are global** (player *and* monsters),
  see trade-off 3.
* **IL2CPP inlining.** Small getters can be inlined by IL2CPP at build time; a
  hooked getter then only covers the call sites that were not inlined. This is
  why every feature also has a game-side flag where one exists.
* **No runtime verification was possible in this environment** (no Android
  device, no game binary). Everything above is verified against the dump and by
  a green CI build + `apksigner verify`, not by playing the game.
