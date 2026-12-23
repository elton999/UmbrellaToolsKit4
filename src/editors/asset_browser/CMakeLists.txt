cmake_minimum_required (VERSION 3.10)
project(asset_browser VERSION 0.1.0 LANGUAGES CXX)

if(NOT TARGET umbrella)
  add_subdirectory("../../engine" "${CMAKE_CURRENT_SOURCE_DIR}/")
endif()

if(NOT TARGET core)
  add_subdirectory("../../engine/core" "${CMAKE_CURRENT_SOURCE_DIR}/core")
endif()

set(asset_browser_sources
"content_build/BuildContentMethod.h"
"content_build/CopyFileBuildContentIntegration.h"
"content_build/CopyFileBuildContentIntegration.cpp"
"BuildListResource.h"
"BuildListResource.cpp"
"AssetsManager.h"
"AssetsManager.cpp"
"BrowserAssetWindow.h"
"BrowserAssetWindow.cpp"
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_executable(asset_browser "main.cpp"  ${asset_browser_sources})
elseif(WIN32 AND CMAKE_BUILD_TYPE STREQUAL "Release")
  add_executable(asset_browser WIN32 "main.cpp" ${asset_browser_sources})
  if(MSVC)
    target_link_options(asset_browser PRIVATE "/SUBSYSTEM:WINDOWS" "/ENTRY:mainCRTStartup")
  endif()

  if(MINGW)
    target_link_options(asset_browser PRIVATE "-mwindows")
  endif()
else()
  add_executable(asset_browser "main.cpp" ${asset_browser_sources})
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_link_libraries(asset_browser PRIVATE umbrella core)
else()
  target_link_libraries(asset_browser PRIVATE umbrella core)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_definitions(asset_browser PRIVATE BUILD_DEBUG)
else()
  target_compile_definitions(asset_browser PRIVATE BUILD_RELEASE)
endif()

target_include_directories(asset_browser PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/")
target_link_libraries(asset_browser PUBLIC umbrella core)

enable_testing()
include(CTest)
include(Catch)

add_executable(
   asset_browser_tests
  ${asset_browser_sources}
  "tests/content_build/BuildContentMethodTest.cpp"
  "tests/content_build/CopyFileBuildContentIntegrationTest.cpp"
  "tests/BuildListResource.cpp"
  "tests/AssetManagerTest.cpp"
  )

target_link_libraries(asset_browser_tests PRIVATE Catch2::Catch2WithMain umbrella core)

catch_discover_tests(asset_browser_tests)