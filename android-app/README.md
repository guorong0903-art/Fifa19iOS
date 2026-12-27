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

## Current limitations

The target is an initial SDK integration scaffold. It has not yet been configured, compiled, installed, or run. The generated game code is absent until the user stages their own verified game data and ReXGlue codegen runs. Full-match and Career Mode behavior remain unverified.
