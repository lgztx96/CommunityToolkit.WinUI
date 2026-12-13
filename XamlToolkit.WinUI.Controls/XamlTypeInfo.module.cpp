// Wrapper for the XAML-generated XamlTypeInfo.g.cpp.
#include "pch.h"
#include "winrt_module_imports.h"

#if defined(__MINGW32__)
namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct IXamlUserType;
}
__CRT_UUID_DECL(::winrt::XamlToolkit::WinUI::Controls::implementation::IXamlUserType,
				0x63A5FDC1, 0x874E, 0x4D22, 0x9B, 0xC7, 0xA0, 0xE3, 0x48, 0x8A, 0xD5, 0xB2)
#endif

// Individual .h files whose implementation:: types are needed
// by XamlTypeInfo.g.cpp but not included by it directly.
#include "CameraPreview/CameraPreview.h"
#include "ColorPicker/AccentColorConverter.h"
#include "ColorPicker/ColorPicker.h"
#include "ColorPicker/ColorPickerButton.h"
#include "ColorPicker/ColorPickerSlider.h"
#include "ColorPicker/ColorPreviewer.h"
#include "ColorPicker/ColorToHexConverter.h"
#include "ColorPicker/ContrastBrushConverter.h"
#include "ColorPicker/NullToTransparentConverter.h"
#include "SettingsControls/Helpers/CornerRadiusConverter.h"
#include "Segmented/EqualPanel.h"
#include "Sizers/GridSplitter/GridSplitter.h"
#include "HeaderedControls/HeaderedContentControl/HeaderedContentControl.h"
#include "HeaderedControls/HeaderedItemsControl/HeaderedItemsControl.h"
#include "HeaderedControls/HeaderedTreeView/HeaderedTreeView.h"
#include "ImageCropper/ImageCropper.h"
#include "ImageCropper/ImageCropperThumb.h"
#include "LayoutTransformControl/LayoutTransformControl.h"
#include "MetadataControl/MetadataControl.h"
#include "MetadataControl/MetadataItem.h"
#include "Sizers/PropertySizer/PropertySizer.h"
#include "RadialGauge/RadialGauge.h"
#include "RangeSelector/RangeSelector.h"
#include "RichSuggestBox/RichSuggestBox.h"
#include "Segmented/Segmented.h"
#include "Segmented/SegmentedItem.h"
#include "Segmented/SegmentedMarginConverter.h"
#include "SettingsControls/SettingsCard/SettingsCard.h"
#include "SettingsControls/SettingsExpander/SettingsExpander.h"
#include "SettingsControls/SettingsExpander/SettingsExpanderItemStyleSelector.h"
#include "Sizers/SizerBase.h"
#include "Sizers/ContentSizer/ContentSizer.h"
#include "TabbedCommandBar/TabbedCommandBar.h"
#include "TabbedCommandBar/TabbedCommandBarItem.h"
#include "TabbedCommandBar/TabbedCommandBarItemTemplateSelector.h"
#include "TokenizingTextBox/TokenizingTextBox.h"
#include "TokenizingTextBox/TokenizingTextBoxItem.h"
#include "TokenizingTextBox/TokenizingTextBoxStyleSelector.h"
#include "SettingsControls/SettingsCard/SettingsCardAutomationPeer.h"
#include "SettingsControls/SettingsExpander/SettingsExpanderAutomationPeer.h"
#include "Sizers/SizerAutomationPeer.h"
#include "SwitchPresenter/Case.h"
#include "SwitchPresenter/SwitchPresenter.h"
#include "UniformGrid/UniformGrid.h"
#include "WrapPanel/WrapPanel.h"

#if __has_include("Generated Files\\XamlTypeInfo.g.cpp")
#include "Generated Files\\XamlTypeInfo.g.cpp"
#endif