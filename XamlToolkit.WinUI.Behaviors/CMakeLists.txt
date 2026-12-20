set(BEHAVIORS_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Behaviors")
file(GLOB_RECURSE BEHAVIORS_IDLS CONFIGURE_DEPENDS "${BEHAVIORS_SRC}/*.idl")
file(GLOB_RECURSE BEHAVIORS_SOURCES CONFIGURE_DEPENDS "${BEHAVIORS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER BEHAVIORS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER BEHAVIORS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER BEHAVIORS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(BEHAVIORS_MODULE_INCLUDE "XamlToolkit.WinUI.Behaviors;XamlToolkit.WinUI.Animations;XamlToolkit.WinUI.Interactivity;XamlToolkit.WinUI")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(BEHAVIORS_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)
get_target_property(BEHAVIORS_ANIMATIONS_WINMD XamlToolkit.WinUI.Animations TOOLKIT_MERGED_WINMD)
get_target_property(BEHAVIORS_INTERACTIVITY_WINMD XamlToolkit.WinUI.Interactivity TOOLKIT_MERGED_WINMD)

set(BEHAVIORS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${BEHAVIORS_SRC}"
    OUTPUT_DIR "${BEHAVIORS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Behaviors"
    IDLS ${BEHAVIORS_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${BEHAVIORS_CORE_WINMD}"
        "${BEHAVIORS_ANIMATIONS_WINMD}"
        "${BEHAVIORS_INTERACTIVITY_WINMD}"
    MERGED_WINMD_VAR BEHAVIORS_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Behaviors ${BEHAVIORS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Behaviors PRIVATE
        "${BEHAVIORS_SRC}/XamlToolkit.WinUI.Behaviors.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Behaviors
    OUTPUT_DIR "${BEHAVIORS_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${BEHAVIORS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Behaviors"
    COMPONENT_SOURCES_DIR "${BEHAVIORS_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${BEHAVIORS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${BEHAVIORS_CORE_WINMD}"
        "${BEHAVIORS_ANIMATIONS_WINMD}"
        "${BEHAVIORS_INTERACTIVITY_WINMD}"
    MODULE_INCLUDE ${BEHAVIORS_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR BEHAVIORS_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

target_sources(XamlToolkit.WinUI.Behaviors PRIVATE "${BEHAVIORS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Behaviors "${BEHAVIORS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Behaviors)
if(BUILD_SHARED_LIBS)
    target_link_libraries(XamlToolkit.WinUI.Behaviors PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI.ReferenceModules.Animations
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Animations>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Interactivity>")
else()
    target_link_libraries(XamlToolkit.WinUI.Behaviors PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI
        XamlToolkit.WinUI.Animations
        XamlToolkit.WinUI.Interactivity)
endif()
add_dependencies(XamlToolkit.WinUI.Behaviors
    XamlToolkit.WinUI
    XamlToolkit.WinUI.Animations
    XamlToolkit.WinUI.Interactivity)
target_compile_definitions(XamlToolkit.WinUI.Behaviors PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Behaviors PRIVATE
    "${BEHAVIORS_SRC}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Behaviors PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Behaviors"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Behaviors PROPERTY TOOLKIT_MERGED_WINMD "${BEHAVIORS_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Behaviors POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${BEHAVIORS_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Behaviors>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Behaviors
    PROJECT_DIR "${BEHAVIORS_SRC}"
    CODEGEN_DIR "${BEHAVIORS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Behaviors"
    PRI_RESOURCES )
