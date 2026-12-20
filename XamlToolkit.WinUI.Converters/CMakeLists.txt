set(CONVERTERS_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Converters")
file(GLOB_RECURSE CONVERTERS_IDLS CONFIGURE_DEPENDS "${CONVERTERS_SRC}/*.idl")
file(GLOB_RECURSE CONVERTERS_SOURCES CONFIGURE_DEPENDS "${CONVERTERS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER CONVERTERS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER CONVERTERS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER CONVERTERS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(CONVERTERS_MODULE_INCLUDE "XamlToolkit.WinUI.Converters")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)

set(CONVERTERS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
toolkit_compile_idl(
    PROJECT_DIR "${CONVERTERS_SRC}"
    OUTPUT_DIR "${CONVERTERS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Converters"
    IDLS ${CONVERTERS_IDLS}
    REF_WINMDS ${TOOLKIT_WINMDS}
    MERGED_WINMD_VAR CONVERTERS_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Converters ${CONVERTERS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Converters PRIVATE
        "${CONVERTERS_SRC}/XamlToolkit.WinUI.Converters.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Converters
    OUTPUT_DIR "${CONVERTERS_CODEGEN_DIR}/Generated Files"
    COMPONENT_WINMD "${CONVERTERS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Converters"
    COMPONENT_SOURCES_DIR "${CONVERTERS_CODEGEN_DIR}/Generated Files/sources"
    PROJECT_DIR "${CONVERTERS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
    MODULE_INCLUDE ${CONVERTERS_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR CONVERTERS_MODULE_G_CPP)

target_sources(XamlToolkit.WinUI.Converters PRIVATE "${CONVERTERS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Converters "${CONVERTERS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Converters)
target_link_libraries(XamlToolkit.WinUI.Converters PRIVATE XamlToolkit.WinUI.ModuleBuilder)
target_compile_definitions(XamlToolkit.WinUI.Converters PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Converters PRIVATE
    "${CONVERTERS_SRC}"
    ${TOOLKIT_INCLUDES})
set_property(TARGET XamlToolkit.WinUI.Converters PROPERTY TOOLKIT_MERGED_WINMD "${CONVERTERS_MERGED_WINMD}")
set_target_properties(XamlToolkit.WinUI.Converters PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Converters"
    PREFIX "")

add_custom_command(TARGET XamlToolkit.WinUI.Converters POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${CONVERTERS_MERGED_WINMD}
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Converters>"
    COMMENT "Copying the component WinMD next to the DLL")
toolkit_add_component_pri(XamlToolkit.WinUI.Converters
    PROJECT_DIR "${CONVERTERS_SRC}"
    CODEGEN_DIR "${CONVERTERS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Converters"
    PRI_RESOURCES)
