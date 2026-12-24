# Drip Client — mod menu for *Shadow Hunter: Lost World*

A native (arm64-v8a) ImGui mod menu injected into the Unity IL2CPP build of
`com.eapublishing.dhsw.free`. The payload is a single `libanogs.so` built by
NDK; the release APK is produced entirely by GitHub Actions — no local Android
Studio, no manual apktool session.

* every hook offset is mined from `dump/dump_il2cpp.cs` and re-verified in CI
  (`tools/mine.sh verify`) before anything is built;
* what ships, and what was dropped and why: **[HOOKS.md](HOOKS.md)** (generated)
  and **[NOTES.md](NOTES.md)** (hand-written decisions).

---

## 1. Install (device)

1. Open the latest **build-* tag** → download
   `ShadowHunter-LostWorld-<version>-mod.apk`.
2. Uninstall the Play Store / original copy of the game first — the mod is
   signed with a different key, so it cannot update the original. (Uninstalling
   deletes the local save; the game's cloud save is not touched.)
3. Install the APK, grant "install unknown apps" if asked, and launch.
4. The floating **DRIP | SHADOW HUNTER** pill appears top-left over the game.
   Drag it anywhere; tap it to open/close the menu.

Requirements: arm64 device (armeabi-v7a and x86 are **not** built — the prebuilt
`libMunodz.a` only exists for arm64-v8a), Android 5.0+ (the game's own
`minSdk`), and the APK version matching the current dump (see §4).

### Using the menu

The window is the template's own: logo box + tab strip + gear, 1150×700 scaled
by the menu scale (`GScale`), floating `DRIP | CLIENT | APKMOD` chip to open and
close it.

| Tab | What is there |
|-----|----------------|
| **Combat** | God Mode (+ HP override), High Damage (+ value), Instant Win, Enemies Cannot Attack, Skill No Cooldown, Attack Speed, Stats Scale, Game Speed |
| **Player** | Max Level (display), Set Playtime, Unlimited Keys, Server Time Offset |
| **Progress** | Unlock All Maps (star count), Level Max via EXP override, Free Ascend/Evolve (spirit + ancient weapon), Free Upgrade (set weapon/armor), All Rarities, Change Reward With Gacha (+ legendary rate), Unlimited Tickets (+ count), Free Ancient Opals |
| **Unlock** | All Costume Colours, All Characters (free create), All Features, UnBanned Menu, Core: any element equippable, Developer Mode |
| **⚙ gear** | menu scale, Reset All, Collapse, **Feature Check** (per feature: ok / no-hook / value stuck), runtime panel (hooks installed/skipped, offsets live/drift, failed field checks, il2cpp base, screen) |

`Reset All` writes every captured original value back — including the game's own
`CheatTool` flags — so a "stuck" flag can always be cleared without restarting.

If a feature does nothing, open the gear: a method that could not be resolved is
reported as `offset 0: <Class>::<Method>` in the menu *and* in logcat under the
tag `KhanhMods`, and it is never hooked (no crash, no half-install). Field
offsets are re-read from il2cpp metadata at runtime, so a shifted field shows up
as `offsets: n drift` instead of writing into the wrong place.

---

## 2. Build it yourself (GitHub Actions)

Everything is in [`.github/workflows/build.yml`](.github/workflows/build.yml).

1. **Fork / push** this repository to GitHub.
2. **Settings → Secrets and variables → Actions → New repository secret**:

   | Secret | Required | Meaning |
   |--------|----------|---------|
   | `BASE_APK_URL` | for a real mod | link to the **unmodified** game APK — a direct link is best; pixeldrain share pages (`/u/<id>`) are resolved automatically (see §3) |
   | `KEYSTORE` | no | base64 of a `.jks`/`.keystore` (`base64 -w0 release.jks`) |
   | `KEYSTORE_PASSWORD` | no | store password of that keystore |
   | `KEY_ALIAS` | no | key alias inside it |
   | `KEY_PASSWORD` | no | key password (defaults to the store password) |

   Without `KEYSTORE` the workflow generates a throwaway key (alias
   `dripclient`, password `android`) so the pipeline still produces an
   installable, `apksigner`-verified APK. A throwaway key means *your* install is
   not reproducible across builds — every new build needs a reinstall — so a
   real keystore is recommended. The keystore is only ever read from the secret,
   written to `$RUNNER_TEMP`, and never printed.
3. **Actions → "Build Drip Client (Shadow Hunter: Lost World)" → Run workflow**
   (or just push to `main`: paths `app/**`, `.github/**`, `tools/**` trigger it).
   `BASE_APK_URL` can also be overridden per run through the
   `base_apk_url` input.
4. Wait ~40 min: the SDK/NDK download and the NDK build are minutes, the rest is
   decompiling and re-packing the game's 1.2 GB APK, so the job is allowed 75
   minutes (see NOTES.md §5.1). The job fails loudly if any stage is wrong; the
   tail of the build log is posted as a commit comment when it does.
   A verified build of version 60.142.3.0 is 1.19 GB and lands on the release as
   `ShadowHunter-LostWorld-60.142.3.0-mod.apk`.
5. The APK is attached to the run (`drip-client-apk` artifact, 7 days) **and**
   to a `build-<run number>` release as
   `ShadowHunter-LostWorld-<versionName>-mod.apk`.

### What the workflow does, in order

```
tools/mine.sh verify + unity-check   # every hook still exists in the dump
./gradlew :app:assembleDebug         # NDK build -> lib/arm64-v8a/libanogs.so
   -> hard fail if < 100 KB or the Drip marker is missing
curl BASE_APK_URL                    # base game APK
aapt dump badging                    # package + versionName, never hardcoded
apktool d / inject .so / add smali loader / apktool b
zipalign -p -f 4 / apksigner sign / apksigner verify --print-certs
upload artifact + create release
```

The loader is generated from `tools/Loader.smali.tpl` and the manifest is patched
by `tools/inject_manifest.py`, which extends the game's existing
`android:name` application class if it has one (otherwise
`android.app.Application`) and sets `android:extractNativeLibs="true"`.

---

## 3. After every game update: new `BASE_APK_URL`

The mod is version-specific: it is the *same* game binary plus our library, and
the hook offsets belong to one build of the game.

1. Get the **unmodified**, **arm64** APK of the new version — from APKPure /
   APKMirror / APKCombo, matching the installed game version. Prefer the
   `arm64-v8a` split or a universal APK; do **not** use an `arm64-v8a + armeabi-v7a`
   bundle `.xapk` (the workflow takes a plain `.apk`).
2. Upload it somewhere directly downloadable and stable (a GitHub **release
   asset** of your own private repo is the usual choice; the URL must not need a
   login). A `curl -fL` should download a zip. A *share page* works too — the
   fetcher knows the pixeldrain shape (`pixeldrain.com/u/<id>` →
   `pixeldrain.com/api/file/<id>?download`) and will otherwise follow the first
   `.apk` link it finds on the page — but a direct link is one less thing to
   break.
3. Update the secret:
   * GitHub UI → Settings → Secrets → `BASE_APK_URL` → *Update*; **or**
   * `gh secret set BASE_APK_URL --body "https://…/shadow-hunter-1.0.xx.apk"`
4. Re-run the workflow. It reads `package` and `versionName` from the APK itself,
   so nothing else needs editing — the artifact name follows the version
   automatically.
5. If the game's *code* changed (new offsets), refresh `dump/`, re-run
   `tools/mine.sh verify`, fix `app/src/main/jni/Hook.h` / `Struct/Class.h` and
   regenerate `HOOKS.md` with `tools/mine.sh gen`. A shipped library whose
   offsets no longer match logs `offset 0: …` instead of crashing.

If `BASE_APK_URL` is empty the workflow packages a CI self-test APK instead and
names it `Base-<package>-<version>-mod.apk`. That build proves the pipeline
(native lib, smali loader, signing, verification) works — it is not the mod.

---

## 4. Tools in the repository

| Path | Purpose |
|------|---------|
| `tools/mine.sh` | dump indexer / verifier / HOOKS.md + offset-table generator (`index`, `find`, `unity-check`, `verify`, `gen`, `offsets [--check]`, `all`) |
| `tools/gen_offsets.py` | writes `Struct/Offsets.gen.h` from the dump; `--check` fails on a stale table (CI gate) |
| `tools/sigcheck.py` | compares every hook prototype in `Hook.h` with the dumped signature (float vs int, param count) — CI gate |
| `tools/shrink_images.py` | derives the menu-size texture headers from `IMAGE/*.h` |
| `tools/features.tsv` | the 30 feature candidates → dump evidence (26 ship, 2 KOSONG, 2 deferred) |
| `tools/inject_manifest.py` | points `<application>` at the loader, sets `extractNativeLibs` |
| `tools/Loader.smali.tpl` | smali template of `com.drip.client.Loader` (`System.loadLibrary("anogs")`) |
| `app/src/main/jni/` | the payload: `Main.cpp`, `Hook.h`, `Struct/Class.h`, `ConstructMenu.h`, `Misc.h` |
| `dump/` | the IL2CPP dump, the only API source of truth (never packaged into the APK) |

```bash
# sanity check before pushing
tools/mine.sh verify              # every shipped hook still resolves in dump/
tools/mine.sh gen                 # rewrite HOOKS.md from features.tsv
tools/mine.sh offsets --check     # Struct/Offsets.gen.h still matches the dump
python3 tools/sigcheck.py         # hook prototypes vs the dumped signatures
```

Field offsets follow one rule: **nothing reads a raw offset literal**. Each
field is a `DripOff::Field` (declared in `Struct/Class.h`, value generated into
`Struct/Offsets.gen.h`), and the value is *updated at runtime* from il2cpp
metadata the first time the game object is resolved. A field whose offset no
longer lands on a `bool`/`int`/`float` is reported in the menu and never written.
See `NOTES.md` §4.16.

---

## 5. Legal / scope

Single-player, client-side only, for a game you own. Nothing here talks to the
game's backend; anything server-authoritative will not stick. Do not sell builds
and do not use this in a way that breaks the game's ToS or other players — that
is on you, not on this repository.
