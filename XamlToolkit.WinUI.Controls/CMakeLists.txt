set(CONTROLS_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.Controls")
file(GLOB_RECURSE CONTROLS_IDLS CONFIGURE_DEPENDS "${CONTROLS_SRC}/*.idl")
file(GLOB_RECURSE CONTROLS_SOURCES CONFIGURE_DEPENDS "${CONTROLS_SRC}/*.cpp")
foreach(_dir IN ITEMS "Generated Files" obj bin x64 ARM64 Release Debug)
    list(FILTER CONTROLS_IDLS EXCLUDE REGEX "/${_dir}/")
    list(FILTER CONTROLS_SOURCES EXCLUDE REGEX "/${_dir}/")
endforeach()
list(FILTER CONTROLS_SOURCES EXCLUDE REGEX "/module[.]g[.]cpp$")
set(CONTROLS_MODULE_INCLUDE
    "XamlToolkit.WinUI.Controls;XamlToolkit.WinUI.Converters;XamlToolkit.WinUI.Helpers;XamlToolkit.WinUI")
set(CONTROLS_MODULE_EXCLUDE "Microsoft.Graphics.Canvas")

set(CONTROLS_PAGES
    "CameraPreview/CameraPreview.xaml"
    "ColorPicker/ColorPicker.xaml"
    "ColorPicker/ColorPickerButton.xaml"
    "ColorPicker/ColorPickerSlider.xaml"
    "ColorPicker/ColorPreviewer.xaml"
    "HeaderedControls/HeaderedContentControl/HeaderedContentControl.xaml"
    "HeaderedControls/HeaderedItemsControl/HeaderedItemsControl.xaml"
    "HeaderedControls/HeaderedTreeView/HeaderedTreeView.xaml"
    "ImageCropper/ImageCropper.xaml"
    "ImageCropper/ImageCropperThumb.xaml"
    "LayoutTransformControl/LayoutTransformControl.xaml"
    "MetadataControl/MetadataControl.xaml"
    "RadialGauge/RadialGauge.xaml"
    "RangeSelector/RangeSelector.xaml"
    "RichSuggestBox/RichSuggestBox.xaml"
    "Segmented/Segmented.xaml"
    "Segmented/SegmentedItem.xaml"
    "SettingsControls/SettingsCard/SettingsCard.xaml"
    "SettingsControls/SettingsExpander/SettingsExpander.xaml"
    "Sizers/SizerBase.xaml"
    "TabbedCommandBar/TabbedCommandBar.xaml"
    "TabbedCommandBar/TabbedCommandBarItem.xaml"
    "Themes/Generic.xaml"
    "TokenizingTextBox/TokenizingTextBox.xaml"
    "TokenizingTextBox/TokenizingTextBoxItem.AutoSuggestBox.xaml"
    "TokenizingTextBox/TokenizingTextBoxItem.Token.xaml")
set(CONTROLS_PRI_RESOURCES "Sizers/Strings/en-us/Resources.resw")

toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_xaml_reference_winmds(TOOLKIT_XAML_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)
get_target_property(CONTROLS_CORE_WINMD XamlToolkit.WinUI TOOLKIT_MERGED_WINMD)
get_target_property(CONTROLS_HELPERS_WINMD XamlToolkit.WinUI.Helpers TOOLKIT_MERGED_WINMD)
get_target_property(CONTROLS_CONVERTERS_WINMD XamlToolkit.WinUI.Converters TOOLKIT_MERGED_WINMD)

set(CONTROLS_CODEGEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/codegen")
set(CONTROLS_XAML_DIR "${CONTROLS_CODEGEN_DIR}/Generated Files")
toolkit_generate_xaml_provider_idl(
    "${CONTROLS_CODEGEN_DIR}/XamlMetaDataProvider.idl"
    "XamlToolkit.WinUI.Controls")
toolkit_compile_idl(
    PROJECT_DIR "${CONTROLS_SRC}"
    OUTPUT_DIR "${CONTROLS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Controls"
    IDLS ${CONTROLS_IDLS} "${CONTROLS_CODEGEN_DIR}/XamlMetaDataProvider.idl"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${CONTROLS_CORE_WINMD}"
        "${CONTROLS_HELPERS_WINMD}"
        "${CONTROLS_CONVERTERS_WINMD}"
    MERGED_WINMD_VAR CONTROLS_MERGED_WINMD)

add_library(XamlToolkit.WinUI.Controls ${CONTROLS_SOURCES})
if(BUILD_SHARED_LIBS)
    target_sources(XamlToolkit.WinUI.Controls PRIVATE
        "${CONTROLS_SRC}/XamlToolkit.WinUI.Controls.def")
endif()

toolkit_cppwinrt_component(XamlToolkit.WinUI.Controls
    OUTPUT_DIR "${CONTROLS_XAML_DIR}"
    COMPONENT_WINMD "${CONTROLS_MERGED_WINMD}"
    COMPONENT_NAME "XamlToolkit.WinUI.Controls"
    COMPONENT_SOURCES_DIR "${CONTROLS_XAML_DIR}/sources"
    PROJECT_DIR "${CONTROLS_SRC}"
    PCH "pch.h"
    REF_WINMDS ${TOOLKIT_WINMDS}
        "${CONTROLS_CORE_WINMD}"
        "${CONTROLS_HELPERS_WINMD}"
        "${CONTROLS_CONVERTERS_WINMD}"
    MODULE_INCLUDE ${CONTROLS_MODULE_INCLUDE}
    MODULE_EXCLUDE ${CONTROLS_MODULE_EXCLUDE}
    GENERATED_SOURCES_VAR CONTROLS_MODULE_G_CPP
    ${TOOLKIT_FASTABI_FLAG})

toolkit_xaml_compile(XamlToolkit.WinUI.Controls
    PROJECT_DIR "${CONTROLS_SRC}"
    OUTPUT_DIR "${CONTROLS_XAML_DIR}"
    GEN_DIR "${CONTROLS_CODEGEN_DIR}"
    PROJECT_NAME "XamlToolkit.WinUI.Controls"
    ROOT_NAMESPACE "XamlToolkit.WinUI.Controls"
    PRI_INDEX_NAME "XamlToolkit.WinUI.Controls"
    PAGES ${CONTROLS_PAGES}
    PRI_RESOURCES ${CONTROLS_PRI_RESOURCES}
    REF_WINMDS ${TOOLKIT_XAML_WINMDS}
        "${CONTROLS_CORE_WINMD}"
        "${CONTROLS_HELPERS_WINMD}"
        "${CONTROLS_CONVERTERS_WINMD}"
    LOCAL_ASSEMBLY "${CONTROLS_MERGED_WINMD}")

toolkit_generate_pri(XamlToolkit.WinUI.Controls
    PROJECT_DIR "${CONTROLS_SRC}"
    XAML_OUTPUT_DIR "${CONTROLS_XAML_DIR}"
    STAGE_DIR "${CONTROLS_CODEGEN_DIR}/pri"
    PROJECT_NAME "XamlToolkit.WinUI.Controls"
    PRI_INDEX_NAME "XamlToolkit.WinUI.Controls"
    PAGES ${CONTROLS_PAGES}
    PRI_RESOURCES ${CONTROLS_PRI_RESOURCES}
    OUTPUT "${CONTROLS_CODEGEN_DIR}/XamlToolkit.WinUI.Controls.pri")

target_sources(XamlToolkit.WinUI.Controls PRIVATE "${CONTROLS_MODULE_G_CPP}")

toolkit_apply_common_settings(XamlToolkit.WinUI.Controls "${CONTROLS_SRC}/pch.h")
toolkit_link_windowsappsdk(XamlToolkit.WinUI.Controls)
if(BUILD_SHARED_LIBS)
    target_link_libraries(XamlToolkit.WinUI.Controls PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI.ReferenceModules
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Helpers>"
        "$<TARGET_LINKER_FILE:XamlToolkit.WinUI.Converters>"
        "${TOOLKIT_WEBVIEW2_LIB_DIR}/WebView2LoaderStatic.lib")
else()
    target_link_libraries(XamlToolkit.WinUI.Controls PRIVATE
        XamlToolkit.WinUI.ModuleBuilder
        XamlToolkit.WinUI
        XamlToolkit.WinUI.Helpers
        XamlToolkit.WinUI.Converters
        "${TOOLKIT_WEBVIEW2_LIB_DIR}/WebView2LoaderStatic.lib")
endif()
add_dependencies(XamlToolkit.WinUI.Controls
    XamlToolkit.WinUI
    XamlToolkit.WinUI.Helpers
    XamlToolkit.WinUI.Converters)
target_compile_definitions(XamlToolkit.WinUI.Controls PRIVATE _WINRT_DLL)
target_include_directories(XamlToolkit.WinUI.Controls PRIVATE
    "${CONTROLS_SRC}"
    "${CONTROLS_CODEGEN_DIR}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.Controls PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.Controls"
    PREFIX "")
set_property(TARGET XamlToolkit.WinUI.Controls
    PROPERTY TOOLKIT_MERGED_WINMD "${CONTROLS_MERGED_WINMD}")

add_custom_command(TARGET XamlToolkit.WinUI.Controls POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CONTROLS_MERGED_WINMD}"
        "${CONTROLS_CODEGEN_DIR}/XamlToolkit.WinUI.Controls.pri"
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Controls>"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CONTROLS_CODEGEN_DIR}/pri/embed/XamlToolkit.WinUI.Controls"
        "$<TARGET_FILE_DIR:XamlToolkit.WinUI.Controls>/XamlToolkit.WinUI.Controls"
    COMMENT "Copying the component WinMD, PRI and XBF resources next to the DLL")