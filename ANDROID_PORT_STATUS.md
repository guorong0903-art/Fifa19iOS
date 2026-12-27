# Android ARM64 Port — Engineering Status

## Goal

Build a native Android ARM64 application for the FIFA 19 Legacy Edition recompilation. This is not cloud streaming and not an Android wrapper around the iOS binary. Target ABI: `arm64-v8a`; graphics: Vulkan; input/audio: native Android/SDL; game data: supplied locally by the user.

## Verified project state (2026-12-28)

- The existing project is an iOS/macOS port based on ReXGlue 0.13.1 and a custom XeniOS/Metal driver.
- The iOS host uses Objective-C++/UIKit and iOS RemoteIO audio. Its app shell and Metal driver cannot simply be relinked into an Android APK.
- The existing game manifest pins ReXGlue 0.13.1.
- Upstream ReXGlue v0.16.0 added Android ARM64 support for API 34+, Vulkan, and an `android-arm64` CMake preset, plus `rexglue_add_android_apk`. v0.16.1 is the latest stable release checked for this plan; it fixes additional codegen/runtime issues and has no breaking changes relative to v0.16.0. The 0.16.0 migration from older releases is breaking.
- Therefore the next SDK baseline should be v0.16.1, but the project's manifest, codegen outputs, runtime integration, and all modules must be migrated and rebuilt together. Merely changing a CMake platform flag is not sufficient.
- The current repository contains no Android app host, Android-specific audio/input integration, or Android build workflow.

## Implementation plan

### A. SDK migration
1. Pin ReXGlue v0.16.1 and initialize its complete submodule set.
2. Apply the documented 0.13.1-to-0.16.x migration, update the project manifest and codegen template.
3. Regenerate the entry executable and all three game modules from the user's legally obtained, hash-verified game data.
4. Rebuild every module and runtime component against the same SDK. Never mix 0.13.1 and 0.16.x binaries.

### B. Android host
1. Add an Android SDL3 entry point and APK packaging through `rexglue_add_android_apk`.
2. Replace UIKit lifecycle/window handling with Android/SDL lifecycle and native surface handling.
3. Use the SDK's Android audio integration; remove the iOS RemoteIO dependency from the Android target.
4. Map the existing Xbox controller abstraction to touch controls and physical controllers; enforce landscape orientation.
5. Use Android's system document picker and preserve content-URI support for game data access.

### C. Vulkan graphics
1. Start with the upstream ReXGlue Vulkan/Xenos GPU driver; do not port the custom Metal driver as the first approach.
2. Build the Vulkan driver and shader/pipeline cache against v0.16.1.
3. Test swapchain/surface recreation, shader compilation, render-target resolves, texture formats, synchronization and device loss on physical ARM64 hardware.
4. Add GPU, memory and thermal telemetry.

### D. Acceptance gates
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

**Research and architecture documentation only. No Android APK has been built or tested.** The iOS source and default branch remain unchanged. The next engineering milestone is the v0.16.1 SDK migration followed by a minimal Android host build.

## Legal/data boundary

Do not commit FIFA executable code, game assets, disc images, or generated proprietary game code. The build expects the user to supply compatible game data locally. This repository should contain only project source, build recipes, and test documentation.
