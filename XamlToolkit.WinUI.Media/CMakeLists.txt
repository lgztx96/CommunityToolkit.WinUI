set(MEDIA_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Media")
file(GLOB_RECURSE MEDIA_IDLS CONFIGURE_DEPENDS "${MEDIA_SRC}/*.idl")
file(GLOB_RECURSE MEDIA_SOURCES CONFIGURE_DEPENDS "${MEDIA_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER MEDIA_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER MEDIA_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER MEDIA_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(MEDIA_MODULE_INCLUDE "XamlToolkit.WinUI;XamlToolkit.WinUI.Animations;XamlToolkit.WinUI.Media")
set(MEDIA_MODULE_EXCLUDE "Microsoft.Graphics.Canvas")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(MEDIA_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)
get_target_property(MEDIA_ANIMATIONS_WINMD XamlToolkit.WinUI.Animations TOOLKIT_MERGED_WINMD)

set(MEDIA_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${MEDIA_SRC}"
    OUTPUT_DIR "${MEDIA_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Media"
    IDLS ${MEDIA_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${MEDIA_CORE_WINMD}"
        "${MEDIA_ANIMATIONS_WINMD}"
    MERGED_WINMD_VAR MEDIA_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Media ${MEDIA_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Media PRIVATE
        "${MEDIA_SRC}/XamlToolkit.WinUI.Media.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Media
    OUTPUT_DIR "${MEDIA_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${MEDIA_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Media"
    COMPONENT_SOURCES_DIR "${MEDIA_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${MEDIA_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${MEDIA_CORE_WINMD}"
        "${MEDIA_ANIMATIONS_WINMD}"
    MODULE_INCLUDE ${MEDIA_MODULE_INCLUDE}
    MODULE_EXCLUDE ${MEDIA_MODULE_EXCLUDE}
    GENERATED_SOURCES_VAR MEDIA_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

target_sources(XamlToolkit.WinUI.Media PRIVATE "${MEDIA_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Media "${MEDIA_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Media)
if(BUILD_SHARED_LIBS)
    target_link_libraries(XamlToolkit.WinUI.Media PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI.ReferenceModules.Animations
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Animations>")
else()
    target_link_libraries(XamlToolkit.WinUI.Media PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI
        XamlToolkit.WinUI.Animations)
endif()
add_dependencies(XamlToolkit.WinUI.Media
    XamlToolkit.WinUI
    XamlToolkit.WinUI.Animations)
target_compile_definitions(XamlToolkit.WinUI.Media PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Media PRIVATE
    "${MEDIA_SRC}"
    "${MEDIA_SRC}/Effects"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Media PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Media"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Media PROPERTY TOOLKIT_MERGED_WINMD "${MEDIA_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Media POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${MEDIA_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Media>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Media
    PROJECT_DIR "${MEDIA_SRC}"
    CODEGEN_DIR "${MEDIA_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Media"
    PRI_RESOURCES)
