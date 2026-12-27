# Android ARM64 build target

This directory is an isolated Android target. It does not replace or modify the existing iOS app.

## Requirements

- ReXGlue SDK 0.16.0 Android package built/installed on the build host.
- Android NDK with Clang 20+, JDK 17+, Android SDK API 34 and build-tools.
- CMake 3.25+, Ninja Multi-Config, zip and adb.
- The user must stage their own compatible FIFA 19 game data locally; no game binaries or assets are included in this repository.

## Configure

From the repository root, after staging verified game data into `local/input`:

```sh
export ANDROID_NDK_HOME=/path/to/android-ndk
export ANDROID_HOME=/path/to/android-sdk

cmake -S android-app -B android-app/out/build/android-arm64 -G "Ninja Multi-Config" \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-34 \
  -DANDROID_STL=c++_shared \
  -Drexglue_DIR=/path/to/rexglue/out/install/android-arm64/lib/cmake/rexglue
```

## Build

```sh
cmake --build android-app/out/build/android-arm64 --config Debug --target fifa19_android
```

Expected SDK output path:

`android-app/out/build/android-arm64/fifa19_android/Debug/fifa19_android.apk`

This is a development/debug-signed APK. It is not a production-signed release.

## Cloud build validation

The repository includes `.github/workflows/android-build.yml`. A push to the Android branch that changes this workflow or `android-app/**` starts a GitHub Actions job that:

1. Installs Java 17, Android API 34/build tools and the current Android NDK.
2. Checks out the pinned ReXGlue v0.16.0 source and its submodules.
3. Builds and installs the ReXGlue Android ARM64 SDK.
4. Configures this Android app with the NDK toolchain.
5. Checks whether the user's local game inputs are present.

The workflow deliberately does not download, store or publish FIFA game files. If game inputs are absent, it stops after configuration and uploads diagnostic CMake files; it does not claim to have produced an APK. Inspect the run under the repository's **Actions** tab.

## Current limitations

The target is an initial SDK integration scaffold. It has not yet been configured, compiled, installed, or run. The generated game code is absent until the user stages their own verified game data and ReXGlue codegen runs. Full-match and Career Mode behavior remain unverified.
