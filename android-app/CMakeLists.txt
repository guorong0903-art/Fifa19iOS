cmake_minimum_required(VERSION 3.25)
project(fifa19 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT ANDROID)
  message(FATAL_ERROR "Configure this target with the Android NDK toolchain (arm64-v8a, API 34+).")
endif ()

if (REXSDK_DIR)
  add_subdirectory("${REXSDK_DIR}" rexglue-sdk)
else ()
  find_package(rexglue 0.16.0 REQUIRED CONFIG)
endif ()

# The Android-specific manifest is kept separate from the existing iOS 0.13.1 build.
rexglue_project(fifa19 OUTPUT_DIR generated/default)

add_library(fifa19 SHARED src/main.cpp)
rexglue_setup_target(fifa19)

rexglue_add_android_apk(
  fifa19_android
  TARGET fifa19
  PACKAGE org.fifa19recomp.android
  LABEL "FIFA 19"
)
