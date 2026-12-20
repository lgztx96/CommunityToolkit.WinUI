set(LABS_SRC "${TOOLKIT_ROOT}/XamlToolkit.Labs.WinUI")
file(GLOB_RECURSE LABS_IDLS CONFIGURE_DEPENDS "${LABS_SRC}/*.idl")
file(GLOB_RECURSE LABS_SOURCES CONFIGURE_DEPENDS "${LABS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER LABS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER LABS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER LABS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(LABS_MODULE_INCLUDE
    "XamlToolkit.Labs.WinUI;XamlToolkit.WinUI.Controls;XamlToolkit.WinUI.Helpers;XamlToolkit.WinUI")

set(LABS_PAGES
    "Adorners/Adorner.xaml"
    "Adorners/AdornerDecorator.xaml"
    "Adorners/ResizeElement/ResizeElementAdorner.xaml"
    "Adorners/ResizeElement/Thumb/ResizeThumb.xaml"
    "DataTable/DataColumn.xaml"
    "GradientSlider/GradientSliderStyle.xaml"
    "GradientSlider/GradientSliderThumbStyle.xaml"
    "Marquee/Marquee.xaml"
    "OpacityMaskView/OpacityMaskView.xaml"
    "Ribbon/RibbonStyle.xaml"
    "Shimmer/Shimmer.xaml"
    "Styles/StoreNavigationViewStyle.xaml"
    "Themes/Generic.xaml"
    "TokenView/TokenItem.xaml"
    "TokenView/TokenView.xaml")

toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_xaml_reference_winmds(TOOLKIT_XAML_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(LABS_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)
get_target_property(LABS_ANIMATIONS_WINMD XamlToolkit.WinUI.Animations TOOLKIT_MERGED_WINMD)
get_target_property(LABS_INTERACTIVITY_WINMD XamlToolkit.WinUI.Interactivity TOOLKIT_MERGED_WINMD)
get_target_property(LABS_CONVERTERS_WINMD XamlToolkit.WinUI.Converters TOOLKIT_MERGED_WINMD)
get_target_property(LABS_HELPERS_WINMD XamlToolkit.WinUI.Helpers TOOLKIT_MERGED_WINMD)
get_target_property(LABS_CONTROLS_WINMD XamlToolkit.WinUI.Controls TOOLKIT_MERGED_WINMD)

set(LABS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
set(LABS_XAML_DIR "${LABS_CODEGEN_DIR}/Generated Files")
toolkit_generate_xaml_provider_idl(
    "${LABS_CODEGEN_DIR}/XamlMetaDataProvider.idl"
    "XamlToolkit.Labs.WinUI")
toolkit_compile_idl(
    PROJECT_DIR "${LABS_SRC}"
    OUTPUT_DIR "${LABS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.Labs.WinUI"
    IDLS ${LABS_IDLS} "${LABS_CODEGEN_DIR}/XamlMetaDataProvider.idl"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${LABS_CORE_WINMD}"
        "${LABS_ANIMATIONS_WINMD}"
        "${LABS_INTERACTIVITY_WINMD}"
        "${LABS_CONVERTERS_WINMD}"
        "${LABS_HELPERS_WINMD}"
        "${LABS_CONTROLS_WINMD}"
    MERGED_WINMD_VAR LABS_MERGED_WINMD)

add_library(XamlToolkit.Labs.WinUI ${LABS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.Labs.WinUI PRIVATE
        "${LABS_SRC}/XamlToolkit.Labs.WinUI.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.Labs.WinUI
    OUTPUT_DIR "${LABS_XAML_DIR}"
    COMPONENT_WINMD "${LABS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.Labs.WinUI"
    COMPONENT_SOURCES_DIR "${LABS_XAML_DIR}/sources"
    PROJECT_DIR "${LABS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${LABS_CORE_WINMD}"
        "${LABS_ANIMATIONS_WINMD}"
        "${LABS_INTERACTIVITY_WINMD}"
        "${LABS_CONVERTERS_WINMD}"
        "${LABS_HELPERS_WINMD}"
        "${LABS_CONTROLS_WINMD}"
    MODULE_INCLUDE ${LABS_MODULE_INCLUDE}
    GENERATED_SOURCES_VAR LABS_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

toolkit_xaml_compile(XamlToolkit.Labs.WinUI
    PROJECT_DIR "${LABS_SRC}"
    OUTPUT_DIR "${LABS_XAML_DIR}"
    GEN_DIR "${LABS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.Labs.WinUI"
    ROOT_NAMESPACE "XamlToolkit.Labs.WinUI"
    PRI_INDEX_NAME "XamlToolkit.Labs.WinUI"
    PAGES ${LABS_PAGES}
    REF_WINMDS ${TOOLKIT_XAML_WINMDS}
        "${LABS_CORE_WINMD}"
        "${LABS_ANIMATIONS_WINMD}"
        "${LABS_INTERACTIVITY_WINMD}"
        "${LABS_CONVERTERS_WINMD}"
        "${LABS_HELPERS_WINMD}"
        "${LABS_CONTROLS_WINMD}"
    LOCAL_ASSEMBLY "${LABS_MERGED_WINMD}")

toolkit_generate_pri(XamlToolkit.Labs.WinUI
    PROJECT_DIR "${LABS_SRC}"
    XAML_OUTPUT_DIR "${LABS_XAML_DIR}"
    STAGE_DIR "${LABS_CODEGEN_DIR}/pri"
    PROJECT_NAME "XamlToolkit.Labs.WinUI"
    PRI_INDEX_NAME "XamlToolkit.Labs.WinUI"
    PAGES ${LABS_PAGES}
    OUTPUT "${LABS_CODEGEN_DIR}/XamlToolkit.Labs.WinUI.pri")

target_sources(XamlToolkit.Labs.WinUI PRIVATE "${LABS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.Labs.WinUI "${LABS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.Labs.WinUI)
if(BUILD_SHARED_LIBS)
    target_link_libraries(XamlToolkit.Labs.WinUI PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI.ReferenceModules.Labs
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Animations>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Interactivity>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Converters>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Helpers>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Controls>"
        "${TOOLKIT_WEBVIEW2_LIB_DIR}/WebView2LoaderStatic.lib")
else()
    target_link_libraries(XamlToolkit.Labs.WinUI PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI
        XamlToolkit.WinUI.Animations
        XamlToolkit.WinUI.Interactivity
        XamlToolkit.WinUI.Converters
        XamlToolkit.WinUI.Helpers
        XamlToolkit.WinUI.Controls
        "${TOOLKIT_WEBVIEW2_LIB_DIR}/WebView2LoaderStatic.lib")
endif()
add_dependencies(XamlToolkit.Labs.WinUI
    XamlToolkit.WinUI
    XamlToolkit.WinUI.Animations
    XamlToolkit.WinUI.Interactivity
    XamlToolkit.WinUI.Converters
    XamlToolkit.WinUI.Helpers
    XamlToolkit.WinUI.Controls)
target_compile_definitions(XamlToolkit.Labs.WinUI PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.Labs.WinUI PRIVATE
    "${LABS_SRC}"
    "${LABS_CODEGEN_DIR}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.Labs.WinUI PROPERTIES
    OUTPUT_NAME "XamlToolkit.Labs.WinUI"
    PREFIX "")
set_property(TARGET XamlToolkit.Labs.WinUI
    PROPERTY TOOLKIT_MERGED_WINMD "${LABS_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.Labs.WinUI POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${LABS_MERGED_WINMD}"
        "${LABS_CODEGEN_DIR}/XamlToolkit.Labs.WinUI.pri"
        "$<TARGET_FILE_DIR:XamlToolkit.Labs.WinUI>"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${LABS_CODEGEN_DIR}/pri/embed/XamlToolkit.Labs.WinUI"
        "$<TARGET_FILE_DIR:XamlToolkit.Labs.WinUI>/XamlToolkit.Labs.WinUI"
    COMMENT "Copying the component WinMD, PRI and XBF resources next to the DLL")