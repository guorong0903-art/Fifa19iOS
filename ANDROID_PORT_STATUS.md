# Android ARM64 Port — Engineering Status

## Goal

Build a native Android ARM64 application for the FIFA 19 Legacy Edition recompilation. This is not cloud streaming and not an Android wrapper around the iOS binary. The target is `arm64-v8a`, Vulkan rendering, on-device input/audio, and locally supplied game data.

## Verified upstream facts (2026-12-28)

- The existing project is an iOS/macOS port based on ReXGlue 0.13.1 and a custom XeniOS/Metal driver.
- The current iOS host is Objective-C++/UIKit and links iOS-specific RemoteIO audio and Metal presentation code. Those files cannot be reused as an Android application shell.
- The existing iOS runtime build instructions target iOS and include iOS-only patches. They are not an Android toolchain configuration.
- ReXGlue upstream added native Android ARM64 support in v0.16.0. Its documented target is Android API 34+, ABI `arm64-v8a`, Vulkan, NDK Clang 20+, JDK 17+, and the Android SDK. The SDK provides `rexglue_add_android_apk`.
- The repository's current game manifest pins SDK version 0.13.1. ReXGlue 0.16.0 has breaking changes and requires rebuilding generated programs, modules, and graphics drivers against the new SDK. Therefore the existing generated-code/build integration must be migrated and revalidated; changing only CMake flags is not sufficient.
- The current repository has no Android app shell, Android CMake target, Android audio/input integration, Vulkan driver integration, or Android CI workflow.

## Implementation stages

### A. SDK/API migration (blocking prerequisite)
1. Pin a specific ReXGlue release with Android support (initial target: v0.16.0; evaluate newer stable releases before final pin).
2. Read its migration notes and update the project manifest/codegen templates as required.
3. Regenerate the main executable and all three game modules from the user's legally obtained, hash-verified disc revision.
4. Rebuild every module and renderer against the same SDK revision.
5. Record compiler and runtime compatibility issues; do not silently mix 0.13.1 and 0.16.x artifacts.

### B. Android host application
1. Add a native Android SDL3 entry point and APK packaging target using `rexglue_add_android_apk`.
2. Replace UIKit lifecycle/window handling with Android/SDL lifecycle and native surface handling.
3. Replace RemoteIO with the SDK-supported Android audio path.
4. Map touch controls to the existing Xbox controller abstraction; preserve landscape orientation and configurable overlay layout.
5. Implement Android document/file-picker integration. Treat content URIs as first-class paths; do not assume an ISO can be opened through a raw filesystem path.

### C. Graphics
1. Use the upstream ReXGlue Vulkan/Xenos GPU path first; do not attempt to port the custom iOS Metal driver to Android.
2. Build the Vulkan driver and shader/pipeline cache against the exact selected SDK.
3. Validate surface recreation, swapchain resize, shader compilation, render-target resolves, texture formats, and GPU synchronization on physical ARM64 devices.
4. Add GPU/thermal/performance telemetry and graceful fallback for memory pressure.

### D. Acceptance gates
- [ ] Android ARM64 APK configures and packages successfully.
- [ ] APK installs and launches on a physical Android 14+ device.
- [ ] Game data picker imports/opens the verified user-owned game data.
- [ ] Main menu is interactive; audio and touch controls work.
- [ ] Pre-match 3D scene renders without missing major effects.
- [ ] A complete exhibition match can be started and finished.
- [ ] Career mode can be entered, saved, closed, and resumed.
- [ ] No critical crash during a 30-minute thermal/performance test.
- [ ] Test device, Android version, build SHA, logs, frame-time and memory results are recorded.

## Current status

**Architecture/research only. No Android APK has been built or tested yet.** The iOS branch remains unchanged. The next code milestone is the ReXGlue 0.16.x migration and a minimal Android host target; it is not yet honest to label this project playable on Android.

## Legal/data boundary

This repository must not contain FIFA executable code, game assets, disc images, or generated proprietary game code. The build expects the user to supply their own legally obtained compatible game data locally. Only project source, build recipes, and test documentation belong in this repository.
