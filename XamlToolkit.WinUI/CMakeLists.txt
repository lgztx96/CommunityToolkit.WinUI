set(CORE_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI")
file(GLOB_RECURSE CORE_IDLS CONFIGURE_DEPENDS "${CORE_SRC}/*.idl")
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "${CORE_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER CORE_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER CORE_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER CORE_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(CORE_MODULE_INCLUDE "XamlToolkit.WinUI")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)

set(CORE_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${CORE_SRC}"
    OUTPUT_DIR "${CORE_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI"
    IDLS ${CORE_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS}
    MERGED_WINMD_VAR CORE_MERGED_WINMD)

add_library(XamlToolkit.WinUI ${CORE_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI PRIVATE
        "${CORE_SRC}/XamlToolkit.WinUI.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI
    OUTPUT_DIR "${CORE_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${CORE_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI"
    COMPONENT_SOURCES_DIR "${CORE_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${CORE_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
    MODULE_INCLUDE ${CORE_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR CORE_MODULE_G_CPP)

target_sources(XamlToolkit.WinUI PRIVATE "${CORE_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI "${CORE_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI)
target_link_libraries(XamlToolkit.WinUI PRIVATE XamlToolkit.WinUI.ModuleBuilder)
target_compile_definitions(XamlToolkit.WinUI PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI PRIVATE
    "${CORE_SRC}"
    ${TOOLKIT_INCLUDES})
set_property(TARGET XamlToolkit.WinUI PROPERTY TOOLKIT_MERGED_WINMD "${CORE_MERGED_WINMD}")
set_target_properties(XamlToolkit.WinUI PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI"
    PREFIX "")

add_custom_command(TARGET XamlToolkit.WinUI POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${CORE_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI
    PROJECT_DIR "${CORE_SRC}"
    CODEGEN_DIR "${CORE_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI"
    PRI_RESOURCES)
