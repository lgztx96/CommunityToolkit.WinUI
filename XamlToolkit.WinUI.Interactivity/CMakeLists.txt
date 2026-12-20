set(INTERACTIVITY_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Interactivity")
file(GLOB_RECURSE INTERACTIVITY_IDLS CONFIGURE_DEPENDS "${INTERACTIVITY_SRC}/*.idl")
file(GLOB_RECURSE INTERACTIVITY_SOURCES CONFIGURE_DEPENDS "${INTERACTIVITY_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER INTERACTIVITY_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER INTERACTIVITY_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER INTERACTIVITY_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
file(GLOB_RECURSE INTERACTIVITY_RESW CONFIGURE_DEPENDS RELATIVE "${INTERACTIVITY_SRC}"
    "${INTERACTIVITY_SRC}/Resources/*/Strings.resw")
set(INTERACTIVITY_MODULE_INCLUDE "XamlToolkit.WinUI.Interactivity")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)

set(INTERACTIVITY_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${INTERACTIVITY_SRC}"
    OUTPUT_DIR "${INTERACTIVITY_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Interactivity"
    IDLS ${INTERACTIVITY_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS}
    MERGED_WINMD_VAR INTERACTIVITY_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Interactivity ${INTERACTIVITY_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Interactivity PRIVATE
        "${INTERACTIVITY_SRC}/XamlToolkit.WinUI.Interactivity.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Interactivity
    OUTPUT_DIR "${INTERACTIVITY_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${INTERACTIVITY_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Interactivity"
    COMPONENT_SOURCES_DIR "${INTERACTIVITY_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${INTERACTIVITY_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
    MODULE_INCLUDE ${INTERACTIVITY_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR INTERACTIVITY_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

target_sources(XamlToolkit.WinUI.Interactivity PRIVATE "${INTERACTIVITY_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Interactivity "${INTERACTIVITY_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Interactivity)
target_link_libraries(XamlToolkit.WinUI.Interactivity PRIVATE XamlToolkit.WinUI.ModuleBuilder)
target_compile_definitions(XamlToolkit.WinUI.Interactivity PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Interactivity PRIVATE
    "${INTERACTIVITY_SRC}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Interactivity PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Interactivity"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Interactivity PROPERTY TOOLKIT_MERGED_WINMD "${INTERACTIVITY_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Interactivity POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${INTERACTIVITY_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Interactivity>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Interactivity
    PROJECT_DIR "${INTERACTIVITY_SRC}"
    CODEGEN_DIR "${INTERACTIVITY_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Interactivity"
    PRI_RESOURCES ${INTERACTIVITY_RESW})
