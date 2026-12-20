set(ANIMATIONS_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Animations")
file(GLOB_RECURSE ANIMATIONS_IDLS CONFIGURE_DEPENDS "${ANIMATIONS_SRC}/*.idl")
file(GLOB_RECURSE ANIMATIONS_SOURCES CONFIGURE_DEPENDS "${ANIMATIONS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER ANIMATIONS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER ANIMATIONS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER ANIMATIONS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(ANIMATIONS_MODULE_INCLUDE "XamlToolkit.WinUI.Animations;XamlToolkit.WinUI")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(ANIMATIONS_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)

set(ANIMATIONS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${ANIMATIONS_SRC}"
    OUTPUT_DIR "${ANIMATIONS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Animations"
    IDLS ${ANIMATIONS_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS} "${ANIMATIONS_CORE_WINMD}"
    MERGED_WINMD_VAR ANIMATIONS_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Animations ${ANIMATIONS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Animations PRIVATE
        "${ANIMATIONS_SRC}/XamlToolkit.WinUI.Animations.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Animations
    OUTPUT_DIR "${ANIMATIONS_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${ANIMATIONS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Animations"
    COMPONENT_SOURCES_DIR "${ANIMATIONS_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${ANIMATIONS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS} "${ANIMATIONS_CORE_WINMD}"
    MODULE_INCLUDE ${ANIMATIONS_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR ANIMATIONS_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

target_sources(XamlToolkit.WinUI.Animations PRIVATE "${ANIMATIONS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Animations "${ANIMATIONS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Animations)
if(BUILD_SHARED_LIBS)
    target_link_libraries(XamlToolkit.WinUI.Animations PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI.ReferenceModules
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI>")
else()
    target_link_libraries(XamlToolkit.WinUI.Animations PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI)
endif()
add_dependencies(XamlToolkit.WinUI.Animations XamlToolkit.WinUI)
target_compile_definitions(XamlToolkit.WinUI.Animations PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Animations PRIVATE
    "${ANIMATIONS_SRC}"
    "${ANIMATIONS_SRC}/Xaml"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Animations PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Animations"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Animations PROPERTY TOOLKIT_MERGED_WINMD "${ANIMATIONS_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Animations POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${ANIMATIONS_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Animations>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Animations
    PROJECT_DIR "${ANIMATIONS_SRC}"
    CODEGEN_DIR "${ANIMATIONS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Animations"
    PRI_RESOURCES)
