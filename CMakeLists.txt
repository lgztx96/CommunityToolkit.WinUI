cmake_minimum_required(VERSION 3.31)

# Required by CMake 4.x for import std; must be set before project().
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD
    "451f2fe2-a8a2-47c3-bc32-94786d8fc91b"
    CACHE STRING "Enable CMake experimental import std support" FORCE)

project(XamlToolkit.WinUI LANGUAGES CXX)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)

set(TOOLKIT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(TOOLKIT_CMAKE_DIR "${TOOLKIT_ROOT}/cmake")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
        OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    # Hybrid CRT: static vcruntime/STL, dynamic UCRT.  The objects carry
    # /DEFAULTLIB:libucrt*.lib; replace it with the UCRT import library.
    add_link_options(
        "$<$<CONFIG:Debug>:/NODEFAULTLIB:libucrtd.lib>"
        "$<$<CONFIG:Debug>:/DEFAULTLIB:ucrtd.lib>"
        "$<$<CONFIG:Release>:/NODEFAULTLIB:libucrt.lib>"
        "$<$<CONFIG:Release>:/DEFAULTLIB:ucrt.lib>")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    # clang++ drives lld-link; -Wl forwards the same linker options.
    add_link_options(
        "$<$<CONFIG:Debug>:-Wl,/NODEFAULTLIB:libucrtd.lib,/DEFAULTLIB:ucrtd.lib>"
        "$<$<CONFIG:Release>:-Wl,/NODEFAULTLIB:libucrt.lib,/DEFAULTLIB:ucrt.lib>")
endif()

option(TOOLKIT_ALLOW_EXPERIMENTAL_MODULES
    "Allow TOOLKIT_PROJECTION_MODE=MODULES with a non-MSVC compiler" OFF)
set(TOOLKIT_PROJECTION_MODE "AUTO" CACHE STRING
    "WinRT projection mode: AUTO, MODULES or HEADERS")
set_property(CACHE TOOLKIT_PROJECTION_MODE PROPERTY STRINGS AUTO MODULES HEADERS)
if(NOT TOOLKIT_PROJECTION_MODE MATCHES "^(AUTO|MODULES|HEADERS)$")
    message(FATAL_ERROR
        "TOOLKIT_PROJECTION_MODE must be AUTO, MODULES or HEADERS (got '${TOOLKIT_PROJECTION_MODE}')")
endif()

if(TOOLKIT_PROJECTION_MODE STREQUAL "AUTO")
    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        set(_toolkit_projection_mode MODULES)
    else()
        set(_toolkit_projection_mode FULL_HEADERS)
    endif()
elseif(TOOLKIT_PROJECTION_MODE STREQUAL "HEADERS")
    set(_toolkit_projection_mode FULL_HEADERS)
else()
    set(_toolkit_projection_mode MODULES)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        if(TOOLKIT_ALLOW_EXPERIMENTAL_MODULES)
            message(WARNING
                "TOOLKIT_PROJECTION_MODE=MODULES with ${CMAKE_CXX_COMPILER_ID} is experimental")
        else()
            message(FATAL_ERROR
                "TOOLKIT_PROJECTION_MODE=MODULES is only supported by MSVC; "
                "use TOOLKIT_PROJECTION_MODE=HEADERS with ${CMAKE_CXX_COMPILER_ID}, "
                "or enable TOOLKIT_ALLOW_EXPERIMENTAL_MODULES for a probe build")
        endif()
    endif()
endif()

if(_toolkit_projection_mode STREQUAL "FULL_HEADERS")
    set(TOOLKIT_HEADER_ONLY ON)
else()
    set(TOOLKIT_HEADER_ONLY OFF)
endif()
message(STATUS "WinRT projection mode: ${_toolkit_projection_mode}")

set(TOOLKIT_HEADER_ONLY_ARG "")
if(TOOLKIT_HEADER_ONLY)
    set(TOOLKIT_HEADER_ONLY_ARG HEADER_ONLY)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        set(TOOLKIT_CLANG_CL ON)
        set(CMAKE_CXX_MODULE_STD ON)
        # -mcx16 keeps 16-byte atomics inline instead of calling libatomic.
        add_compile_options(/utf-8 /W4 /bigobj -mcx16 /clang:-flto=thin)
    else()
        set(CMAKE_CXX_MODULE_STD OFF)
        add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -mcx16 -flto=thin)
        add_link_options(-flto=thin)
    endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(TOOLKIT_MINGW ON)
    set(CMAKE_CXX_MODULE_STD OFF)
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -mcx16)
    # WIL detects STL-backed resources through the MSVC <memory> guard.
    add_compile_definitions(_MEMORY_)
    add_compile_definitions(_WIN32_WINNT=0x0A00 WINVER=0x0A00)
else()
    set(CMAKE_CXX_MODULE_STD ON)
    # Global so the CMake-provided std module target sees /utf-8 too.
    add_compile_options(/utf-8 /W4 /bigobj)
endif()

if(TOOLKIT_HEADER_ONLY)
    set(TOOLKIT_WINRT_HEADERS ON)
    set(CMAKE_CXX_MODULE_STD OFF)
endif()

if(NOT TOOLKIT_WINRT_HEADERS)
    add_compile_definitions(USE_WINRT_MODULES)
endif()

# Components implement classic COM interfaces (e.g. IAttachedTimeline).
add_compile_definitions(WINRT_ENABLE_LEGACY_COM)

include_directories("${TOOLKIT_CMAKE_DIR}")
include_directories("${TOOLKIT_ROOT}/include")

list(APPEND CMAKE_MODULE_PATH "${TOOLKIT_CMAKE_DIR}")
include(ToolkitPackages)
include(ToolkitTools)
include(ToolkitCodeGen)
include(ToolkitTarget)

option(TOOLKIT_BUILD_CORE "Build XamlToolkit.WinUI (phase 2)" ON)
option(TOOLKIT_BUILD_CSHARP "Build the C#/WinRT projection projects" ON)
option(TOOLKIT_FASTABI "Generate C++/WinRT fast ABI projections and forwarders" OFF)
option(TOOLKIT_PROBE_ONLY "Build only ModuleBuilder (toolchain probe)" OFF)

set(TOOLKIT_FASTABI_FLAG)
if(TOOLKIT_FASTABI)
    set(TOOLKIT_FASTABI_FLAG FASTABI)
endif()

# Each consumer links one reference provider so module names stay unique per TU.
set(TOOLKIT_REFERENCE_MODULES OFF)
if(TOOLKIT_BUILD_CORE AND NOT TOOLKIT_PROBE_ONLY AND BUILD_SHARED_LIBS)
    set(TOOLKIT_REFERENCE_MODULES ON)
endif()

add_subdirectory(XamlToolkit.WinUI.ModuleBuilder)

foreach(_legacy_provider IN ITEMS fastabi-modules fastabi-animations fastabi-controls)
    if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/${_legacy_provider}")
        file(REMOVE_RECURSE "${CMAKE_CURRENT_BINARY_DIR}/${_legacy_provider}")
    endif()
endforeach()

if(TOOLKIT_REFERENCE_MODULES AND NOT TOOLKIT_HEADER_ONLY)
    add_library(XamlToolkit.WinUI.ReferenceModules STATIC)
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/reference-modules-empty.cpp")
        file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/reference-modules-empty.cpp" "")
    endif()
    target_sources(XamlToolkit.WinUI.ReferenceModules PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/reference-modules-empty.cpp")
    toolkit_apply_common_settings(XamlToolkit.WinUI.ReferenceModules)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules PUBLIC XamlToolkit.WinUI.ModuleBuilder)

    add_library(XamlToolkit.WinUI.ReferenceModules.Animations STATIC)
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/reference-animations-empty.cpp")
        file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/reference-animations-empty.cpp" "")
    endif()
    target_sources(XamlToolkit.WinUI.ReferenceModules.Animations PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/reference-animations-empty.cpp")
    toolkit_apply_common_settings(XamlToolkit.WinUI.ReferenceModules.Animations)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules.Animations PUBLIC XamlToolkit.WinUI.ModuleBuilder)

    add_library(XamlToolkit.WinUI.ReferenceModules.Labs STATIC)
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/reference-labs-empty.cpp")
        file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/reference-labs-empty.cpp" "")
    endif()
    target_sources(XamlToolkit.WinUI.ReferenceModules.Labs PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/reference-labs-empty.cpp")
    toolkit_apply_common_settings(XamlToolkit.WinUI.ReferenceModules.Labs)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules.Labs PUBLIC XamlToolkit.WinUI.ModuleBuilder)
else()
    add_library(XamlToolkit.WinUI.ReferenceModules INTERFACE)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules INTERFACE XamlToolkit.WinUI.ModuleBuilder)
    add_library(XamlToolkit.WinUI.ReferenceModules.Animations INTERFACE)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules.Animations INTERFACE XamlToolkit.WinUI.ModuleBuilder)
    add_library(XamlToolkit.WinUI.ReferenceModules.Labs INTERFACE)
    target_link_libraries(XamlToolkit.WinUI.ReferenceModules.Labs INTERFACE XamlToolkit.WinUI.ModuleBuilder)
endif()

if(NOT TOOLKIT_PROBE_ONLY)
    add_subdirectory(XamlToolkit.WinUI.Converters)
    add_subdirectory(XamlToolkit.WinUI.Interactivity)
endif()

if(TOOLKIT_BUILD_CORE AND NOT TOOLKIT_PROBE_ONLY)
    add_subdirectory(XamlToolkit.WinUI)
    add_subdirectory(XamlToolkit.WinUI.Helpers)
    add_subdirectory(XamlToolkit.WinUI.Animations)
    add_subdirectory(XamlToolkit.WinUI.Behaviors)
    add_subdirectory(XamlToolkit.WinUI.Media)
    add_subdirectory(XamlToolkit.WinUI.Controls)

    if(TOOLKIT_REFERENCE_MODULES)
        toolkit_package_winmds(TOOLKIT_WINMDS)
        get_target_property(_core_winmd XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)
        get_target_property(_interactivity_winmd XamlToolkit.WinUI.Interactivity TOOLKIT_MERGED_WINMD)
        get_target_property(_converters_winmd XamlToolkit.WinUI.Converters TOOLKIT_MERGED_WINMD)
        get_target_property(_helpers_winmd XamlToolkit.WinUI.Helpers TOOLKIT_MERGED_WINMD)
        get_target_property(_animations_winmd XamlToolkit.WinUI.Animations TOOLKIT_MERGED_WINMD)
        get_target_property(_controls_winmd XamlToolkit.WinUI.Controls TOOLKIT_MERGED_WINMD)

        toolkit_cppwinrt_dependency_headers(XamlToolkit.WinUI.ReferenceModules
            ${TOOLKIT_FASTABI_FLAG}
            ${TOOLKIT_HEADER_ONLY_ARG}
            OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/reference-modules"
            DEP_WINMDS
                "${_core_winmd}"
                "${_interactivity_winmd}"
                "${_converters_winmd}"
                "${_helpers_winmd}"
            REF_WINMDS ${TOOLKIT_WINMDS}
            MODULE_INCLUDE
                XamlToolkit.WinUI
                XamlToolkit.WinUI.Interactivity
                XamlToolkit.WinUI.Converters
                XamlToolkit.WinUI.Helpers
            MODULE_IXX_VAR REFERENCE_MODULE_IXX)
        if(NOT TOOLKIT_HEADER_ONLY)
            target_sources(XamlToolkit.WinUI.ReferenceModules PUBLIC
                FILE_SET CXX_MODULES
                BASE_DIRS "${CMAKE_CURRENT_BINARY_DIR}/reference-modules/winrt"
                FILES ${REFERENCE_MODULE_IXX})
        endif()

        toolkit_cppwinrt_dependency_headers(XamlToolkit.WinUI.ReferenceModules.Animations
            ${TOOLKIT_FASTABI_FLAG}
            ${TOOLKIT_HEADER_ONLY_ARG}
            OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/reference-animations"
            DEP_WINMDS
                "${_core_winmd}"
                "${_animations_winmd}"
                "${_interactivity_winmd}"
            REF_WINMDS ${TOOLKIT_WINMDS}
            MODULE_INCLUDE
                XamlToolkit.WinUI
                XamlToolkit.WinUI.Animations
                XamlToolkit.WinUI.Interactivity
            MODULE_IXX_VAR REFERENCE_ANIMATIONS_IXX)
        if(NOT TOOLKIT_HEADER_ONLY)
            target_sources(XamlToolkit.WinUI.ReferenceModules.Animations PUBLIC
                FILE_SET CXX_MODULES
                BASE_DIRS "${CMAKE_CURRENT_BINARY_DIR}/reference-animations/winrt"
                FILES ${REFERENCE_ANIMATIONS_IXX})
        endif()

        toolkit_cppwinrt_dependency_headers(XamlToolkit.WinUI.ReferenceModules.Labs
            ${TOOLKIT_FASTABI_FLAG}
            ${TOOLKIT_HEADER_ONLY_ARG}
            OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/reference-labs"
            DEP_WINMDS
                "${_core_winmd}"
                "${_interactivity_winmd}"
                "${_converters_winmd}"
                "${_helpers_winmd}"
                "${_animations_winmd}"
                "${_controls_winmd}"
            REF_WINMDS ${TOOLKIT_WINMDS}
            MODULE_INCLUDE
                XamlToolkit.WinUI
                XamlToolkit.WinUI.Interactivity
                XamlToolkit.WinUI.Converters
                XamlToolkit.WinUI.Helpers
                XamlToolkit.WinUI.Animations
                XamlToolkit.WinUI.Controls
            MODULE_IXX_VAR REFERENCE_LABS_IXX)
        if(NOT TOOLKIT_HEADER_ONLY)
            target_sources(XamlToolkit.WinUI.ReferenceModules.Labs PUBLIC
                FILE_SET CXX_MODULES
                BASE_DIRS "${CMAKE_CURRENT_BINARY_DIR}/reference-labs/winrt"
                FILES ${REFERENCE_LABS_IXX})
        endif()
    endif()

    add_subdirectory(XamlToolkit.Labs.WinUI)

    if(TOOLKIT_BUILD_CSHARP)
        find_program(TOOLKIT_DOTNET_EXECUTABLE NAMES dotnet)
        if(NOT TOOLKIT_DOTNET_EXECUTABLE)
            message(FATAL_ERROR
                "dotnet was not found; install the .NET SDK or configure with -DTOOLKIT_BUILD_CSHARP=OFF")
        endif()
        include(ToolkitCSharp)

        set(_csharp_root "${TOOLKIT_ROOT}/dotnet")
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Interop
            "${_csharp_root}/XamlToolkit.WinUI/XamlToolkit.WinUI.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Interactivity.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Interactivity/XamlToolkit.WinUI.Interactivity.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Interactivity)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Converters.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Converters/XamlToolkit.WinUI.Converters.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Converters)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Helpers.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Helpers/XamlToolkit.WinUI.Helpers.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Helpers
            DEPENDS XamlToolkit.WinUI.Interop)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Animations.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Animations/XamlToolkit.WinUI.Animations.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Animations
            DEPENDS XamlToolkit.WinUI.Interop)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Behaviors.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Behaviors/XamlToolkit.WinUI.Behaviors.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Behaviors
            DEPENDS
                XamlToolkit.WinUI.Interop
                XamlToolkit.WinUI.Interactivity.Interop
                XamlToolkit.WinUI.Animations.Interop)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Media.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Media/XamlToolkit.WinUI.Media.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Media
            DEPENDS
                XamlToolkit.WinUI.Interop
                XamlToolkit.WinUI.Animations.Interop)
        toolkit_add_csharp_projection(XamlToolkit.WinUI.Controls.Interop
            "${_csharp_root}/XamlToolkit.WinUI.Controls/XamlToolkit.WinUI.Controls.Interop.csproj"
            NATIVE_TARGET XamlToolkit.WinUI.Controls
            DEPENDS
                XamlToolkit.WinUI.Interop
                XamlToolkit.WinUI.Converters.Interop
                XamlToolkit.WinUI.Helpers.Interop)
        toolkit_add_csharp_projection(XamlToolkit.Labs.WinUI.Interop
            "${_csharp_root}/XamlToolkit.Labs.WinUI/XamlToolkit.Labs.WinUI.Interop.csproj"
            NATIVE_TARGET XamlToolkit.Labs.WinUI
            DEPENDS
                XamlToolkit.WinUI.Interop
                XamlToolkit.WinUI.Controls.Interop
                XamlToolkit.WinUI.Helpers.Interop
                XamlToolkit.WinUI.Animations.Interop
                XamlToolkit.WinUI.Interactivity.Interop)

        add_custom_target(XamlToolkit.Interop ALL
            DEPENDS
                XamlToolkit.WinUI.Interop
                XamlToolkit.WinUI.Animations.Interop
                XamlToolkit.WinUI.Behaviors.Interop
                XamlToolkit.WinUI.Controls.Interop
                XamlToolkit.WinUI.Converters.Interop
                XamlToolkit.WinUI.Helpers.Interop
                XamlToolkit.WinUI.Interactivity.Interop
                XamlToolkit.WinUI.Media.Interop
                XamlToolkit.Labs.WinUI.Interop)
    endif()
endif()