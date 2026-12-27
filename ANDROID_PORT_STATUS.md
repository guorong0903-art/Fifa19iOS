# Android ARM64 Port — Engineering Status

## Goal

Build a native Android ARM64 application for the FIFA 19 Legacy Edition recompilation. This is not cloud streaming and not an Android wrapper around the iOS binary. Target ABI: `arm64-v8a`; graphics: Vulkan; input/audio: native Android/SDL; game data: supplied locally by the user.

## Verified project state (2026-12-28)

- The existing project is an iOS/macOS port based on ReXGlue 0.13.1 and a custom XeniOS/Metal driver.
- The iOS host uses Objective-C++/UIKit and iOS RemoteIO audio. Its app shell and Metal driver cannot simply be relinked into an Android APK.
- The existing game manifest pins ReXGlue 0.13.1.
- The upstream release page currently confirms ReXGlue v0.16.0 as the Android-supporting release. It adds Android ARM64 (API 34+, Vulkan), the `android-arm64` CMake preset, and `rexglue_add_android_apk`. Do not assume a later patch release without verifying its release tag and notes.
- The 0.16.0 release explicitly contains breaking changes from earlier SDK versions. Its migration guide says to replace the old generated CMake integration with `find_package(rexglue 0.16.0 REQUIRED CONFIG)` and `rexglue_project(...)`; remove obsolete generated dependency files; and update the title app to use `GetRecompiledModule()`.
- The current repository has no Android app host, Android-specific audio/input integration, or Android build workflow.

## Implementation plan

### A. SDK migration
1. Pin the verified ReXGlue v0.16.0 tag initially; review later stable tags before upgrading.
2. Apply the official 0.13.1-to-0.16.0 migration. Update the manifest, project CMake integration, codegen template and app entry point as required.
3. Regenerate the entry executable and all three game modules from the user's legally obtained, hash-verified game data.
4. Rebuild every module and runtime component against the same SDK. Never mix 0.13.1 and 0.16.0 binaries.

### B. Android host
1. Add an Android SDL3 entry point and APK packaging through `rexglue_add_android_apk`.
2. Build the game program as a shared library on Android; keep the existing platform-specific host source for iOS/macOS in separate targets.
3. Replace UIKit lifecycle/window handling with Android/SDL lifecycle and native surface handling.
4. Use the SDK's Android audio integration; exclude iOS RemoteIO from the Android target.
5. Map the existing Xbox controller abstraction to touch controls and physical controllers; enforce landscape orientation.
6. Use Android's system document picker and preserve content-URI support for game data access.

### C. Vulkan graphics
1. Start with the upstream ReXGlue Vulkan/Xenos GPU driver; do not port the custom Metal driver as the first approach.
2. Build the Vulkan driver and shader/pipeline cache against the exact selected SDK.
3. Test swapchain/surface recreation, shader compilation, render-target resolves, texture formats, synchronization and device loss on physical ARM64 hardware.
4. Add GPU, memory and thermal telemetry.

### D. Build requirements (from the official Android guide)
- Build host: Linux or macOS.
- Android NDK with Clang 20 or newer.
- JDK 17 or newer.
- Android SDK with platform API 34 and build-tools containing `aapt2`, `d8`, `zipalign`, and `apksigner`.
- `ANDROID_NDK_HOME` and `ANDROID_HOME` configured.
- Configure the SDK with the `android-arm64` preset, install it, then configure the game project with `ANDROID_ABI=arm64-v8a`, `ANDROID_PLATFORM=android-34`, and the Android NDK toolchain file.
- The SDK's APK helper creates a debug-signed APK. This is suitable for development/testing, not a production release.

### E. Acceptance gates
- [ ] Android ARM64 APK configures and packages.
- [ ] APK installs and launches on a physical Android 14+ device.
- [ ] System picker can open the verified, user-owned game data.
- [ ] Main menu, sound and touch/controller input work.
- [ ] Pre-match 3D scene renders correctly.
- [ ] A complete exhibition match can be started and finished.
- [ ] Career mode can be entered, saved, closed and resumed.
- [ ] 30-minute stability/thermal test passes without a critical crash.
- [ ] Device, OS, build SHA, logs, frame time and memory results are recorded.

## Current status

**Research and architecture documentation only. No Android APK has been built or tested.** The iOS source and default branch remain unchanged. The Android branch contains this implementation plan only; it is not yet an Android port. The next engineering milestone is the 0.13.1-to-0.16.0 project migration followed by an Android SDK/runtime build.

## Legal/data boundary

Do not commit FIFA executable code, game assets, disc images, or generated proprietary game code. The build expects the user to supply compatible game data locally. This repository should contain only project source, build recipes, and test documentation.
