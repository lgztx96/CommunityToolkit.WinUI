set(HELPERS_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Helpers")
file(GLOB_RECURSE HELPERS_IDLS CONFIGURE_DEPENDS "${HELPERS_SRC}/*.idl")
file(GLOB_RECURSE HELPERS_SOURCES CONFIGURE_DEPENDS "${HELPERS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER HELPERS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER HELPERS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER HELPERS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(HELPERS_MODULE_INCLUDE "XamlToolkit.WinUI.Helpers;XamlToolkit.WinUI")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(HELPERS_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)

set(HELPERS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${HELPERS_SRC}"
    OUTPUT_DIR "${HELPERS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Helpers"
    IDLS ${HELPERS_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS} "${HELPERS_CORE_WINMD}"
    MERGED_WINMD_VAR HELPERS_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Helpers ${HELPERS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Helpers PRIVATE
        "${HELPERS_SRC}/XamlToolkit.WinUI.Helpers.def")
endif()

toolkit_cppwinrt_dependency_headers(XamlToolkit.WinUI.Helpers
    OUTPUT_DIR "${HELPERS_CODEGEN_DIR}/DependencyHeaders"
    DEP_WINMDS "${HELPERS_CORE_WINMD}"
    REF_WINMDS ${TOOLKIT_WINMDS})

toolkit_cppwinrt_component(XamlToolkit.WinUI.Helpers
    OUTPUT_DIR "${HELPERS_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${HELPERS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Helpers"
    COMPONENT_SOURCES_DIR "${HELPERS_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${HELPERS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS} "${HELPERS_CORE_WINMD}"
    MODULE_INCLUDE ${HELPERS_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR HELPERS_MODULE_G_CPP)

target_sources(XamlToolkit.WinUI.Helpers PRIVATE "${HELPERS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Helpers "${HELPERS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Helpers)
target_link_libraries(XamlToolkit.WinUI.Helpers PRIVATE
    XamlToolkit.WinUI.ModuleBuilder
    XamlToolkit.WinUI)
target_compile_definitions(XamlToolkit.WinUI.Helpers PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Helpers PRIVATE
    "${HELPERS_SRC}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Helpers PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Helpers"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Helpers PROPERTY TOOLKIT_MERGED_WINMD "${HELPERS_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Helpers POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${HELPERS_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Helpers>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Helpers
    PROJECT_DIR "${HELPERS_SRC}"
    CODEGEN_DIR "${HELPERS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Helpers"
    PRI_RESOURCES)
