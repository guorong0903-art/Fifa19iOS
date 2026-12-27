# Android ARM64 Port — Engineering Status

## Goal

Build a native Android ARM64 application for the FIFA 19 Legacy Edition recompilation. This is not cloud streaming and not an Android wrapper around the iOS binary. Target ABI: `arm64-v8a`; graphics: Vulkan; input/audio: native Android/SDL; game data: supplied locally by the user.

## Verified project state (2026-12-28)

- The original iOS/macOS project is based on ReXGlue 0.13.1 and a custom XeniOS/Metal driver.
- ReXGlue v0.16.0 is the verified Android-supporting baseline: Android ARM64 (API 34+, Vulkan), `android-arm64` SDK preset, and `rexglue_add_android_apk`.
- The 0.16.0 release contains breaking changes from earlier SDK versions. The project migration requires `find_package(rexglue 0.16.0 REQUIRED CONFIG)`, `rexglue_project(...)`, generated module API updates, and rebuilding all generated code and runtime components against one SDK version.
- The iOS UIKit/RemoteIO/Metal app shell cannot be reused as an Android app. The Android target must use the SDK's SDL3-based application entry and Vulkan runtime.

## Implemented in this branch

- `android-app/CMakeLists.txt`: isolated Android-only CMake target; requires Android toolchain and ReXGlue 0.16.0; creates an ARM64 APK through `rexglue_add_android_apk`.
- `android-app/src/main.cpp`: native ReXGlue title-app entry using the v0.16.0 `GetRecompiledModule()` API and `REX_TITLE_APP`.
- `android-app/fifa19_manifest.toml`: Android-specific manifest pinned to SDK 0.16.0, preserving the existing iOS manifest at 0.13.1.
- `android-app/README.md`: build prerequisites and configure/build commands.

These are source-level integration files only. They have not yet been configured or compiled. The Android manifest expects locally staged, verified game executables under `local/input`; no game data is committed.

## Next engineering steps

1. Run the verified disc staging process locally with the user's legally obtained compatible game data.
2. Build/install the ReXGlue v0.16.0 Android SDK package on a Linux/macOS host with Android NDK, JDK and SDK.
3. Configure the new Android CMake target and resolve actual compiler/codegen/link errors.
4. Verify that all three recompiled game DLL modules are generated and packaged with the app.
5. Install the debug APK on physical Android 14+ ARM64 hardware and test launch, SDL input/audio, Vulkan rendering, main menu, match flow, and save persistence.
6. Only after match testing succeeds, validate Career Mode end-to-end.

## Acceptance gates

- [ ] Android ARM64 APK configures and packages.
- [ ] APK installs and launches on a physical Android 14+ device.
- [ ] System picker can open the verified, user-owned game data.
- [ ] Main menu, sound and touch/controller input work.
- [ ] Pre-match 3D scene renders correctly.
- [ ] A complete exhibition match can be started and finished.
- [ ] Career Mode can be entered, saved, closed and resumed.
- [ ] 30-minute stability/thermal test passes without a critical crash.
- [ ] Device, OS, build SHA, logs, frame time and memory results are recorded.

## Current status

**Android source scaffold committed; APK not yet built or tested.** The original iOS source and default branch remain unchanged. This is not yet a playable Android port.

## Build requirements

- Linux or macOS build host.
- Android NDK with Clang 20+, JDK 17+, Android SDK API 34 and build tools containing `aapt2`, `d8`, `zipalign`, `apksigner`.
- CMake 3.25+, Ninja Multi-Config, zip and adb.
- Configure ReXGlue with the `android-arm64` preset; configure the app with `ANDROID_ABI=arm64-v8a`, `ANDROID_PLATFORM=android-34`, and the NDK toolchain file.
- The SDK APK helper signs a debug APK only.

## Legal/data boundary

Do not commit FIFA executable code, game assets, disc images, or generated proprietary game code. The build expects compatible game data to be supplied and staged locally by the user. Keep only project source, build recipes, and test documentation in this repository.

## Configuration audit (2026-12-28)

A source-to-source audit was completed against the tagged ReXGlue SDK v0.16.0 implementation, not just its overview documentation:

- Confirmed that `rexglue_project(fifa19 OUTPUT_DIR generated/default)` resolves the manifest name `fifa19_manifest.toml` from the current source directory. The Android CMake source directory is `android-app`, so it selects `android-app/fifa19_manifest.toml` as intended.
- Confirmed that the v0.16.0 built-in `init/main_cpp` template uses `<rex/app/title_app.h>`, the generated `fifa19_init.h`, `GetRecompiledModule()`, and `REX_TITLE_APP`; the Android entry source follows that template.
- Confirmed that the SDK's `rexglue_add_android_apk` accepts the target/package/label arguments currently used and packages the native app library, SDL3 shared library, NDK C++ runtime and SDK runtime files. It also requires a configured Android SDK in `ANDROID_HOME`, a JDK (including javac, jar and keytool), the target Android platform jar and build-tools.
- Compared every executable path in `android-app/fifa19_manifest.toml` with `disc-manifest.json` and the extraction paths in `stage.py`: the entrypoint and all three DLL paths match the verified staging layout under repository-root `local/input`. The Android manifest remains separate from the legacy 0.13.1 manifest.
- Confirmed the SDK CMake implementation wires the entrypoint codegen target as a dependency of the native app target; generated DLL targets are included after codegen emits `dll_targets.cmake`.

This is a static source/API audit only. No local CMake configure, code generation, compiler invocation, APK packaging, device installation or gameplay test has been run. The missing build host/toolchain and locally supplied game files still block those runtime gates.

## Cloud build pipeline added (2026-12-28)

- Added `.github/workflows/android-build.yml` on the Android branch. It runs on pushes affecting `android-app/**` or the workflow itself, and can also be started manually from GitHub Actions.
- The workflow provisions Java 17, Android SDK API 34/build-tools and the latest installed NDK, checks out the pinned ReXGlue v0.16.0 source with submodules, builds/installs the SDK using its `android-arm64` preset, and configures the FIFA Android app against that installed SDK.
- The workflow checks for the four local game inputs expected by the manifest. It never downloads or commits game binaries/assets. If those inputs are absent, the pipeline is designed to stop at the configure/diagnostic stage rather than pretend an APK was built.
- CMake diagnostics are uploaded as a short-lived GitHub Actions artifact (7-day retention).

**Hosted-run feedback:** the first Actions attempt reached Android SDK setup and failed because the setup action tried to install the obsolete SDK package named `tools`. The workflow was corrected to request only `platform-tools`; a new hosted run is currently in progress. The SDK build and app configuration stages have not yet been confirmed successful. No APK, device install, match or Career Mode result is claimed.
