cmake_minimum_required(VERSION 3.24)
project(vst_template VERSION 0.1.0)
set(PLUGIN_NAME "TemplatePlugin")
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES  OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT        OFF CACHE BOOL "" FORCE)

# Create a development symlink from the VST3 system folder to the build output.
# Requires Developer Mode on Windows (Settings → System → For developers).
# Set to OFF in CI or if you prefer to copy the bundle manually.
option(SMTG_CREATE_PLUGIN_LINK "Symlink built .vst3 into the system VST3 folder" ON)

FetchContent_Declare(
    vst3sdk
    GIT_REPOSITORY https://github.com/steinbergmedia/vst3sdk.git
    GIT_TAG        v3.8.0_build_66
    GIT_SHALLOW    TRUE
    GIT_SUBMODULES "cmake base pluginterfaces public.sdk"
)

FetchContent_MakeAvailable(vst3sdk)

add_library(plugin_dsp STATIC)

target_sources(plugin_dsp PRIVATE
    cpp/dsp/placeholder.cpp
)

target_include_directories(plugin_dsp PUBLIC
    cpp/dsp
)

target_compile_features(plugin_dsp PUBLIC cxx_std_17)

configure_file(
    cmake/version.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/version.h
)

smtg_add_vst3plugin(${PLUGIN_NAME}
    SOURCES_LIST
        cpp/src/entry.cpp
        cpp/src/processor.cpp
        cpp/src/controller.cpp
)

target_include_directories(${PLUGIN_NAME}
    PRIVATE
        cpp/src
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_link_libraries(${PLUGIN_NAME}
    PRIVATE
        sdk
        plugin_dsp
)

option(PLUGIN_BUILD_TESTS "Build the test suite" OFF)

if(PLUGIN_BUILD_TESTS)
    enable_testing()
    add_subdirectory(cpp/tests)
endif()