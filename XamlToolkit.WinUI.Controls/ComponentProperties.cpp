#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "CameraPreview/CameraPreview.h"
#include "ColorPicker/FluentColorPalette.h"
#include "ColorPicker/ColorPicker.h"
#include "ColorPicker/ColorPickerButton.h"
#include "ConstrainedBox/ConstrainedBox.h"
#include "DockPanel/DockPanel.h"
#include "HeaderedControls/HeaderedContentControl/HeaderedContentControl.h"
#include "HeaderedControls/HeaderedItemsControl/HeaderedItemsControl.h"
#include "HeaderedControls/HeaderedTreeView/HeaderedTreeView.h"
#include "ImageCropper/ImageCropper.h"
#include "ImageCropper/ImageCropperThumb.h"
#include "LayoutTransformControl/LayoutTransformControl.h"
#include "MetadataControl/MetadataControl.h"
#include "RadialGauge/RadialGauge.h"
#include "RangeSelector/RangeSelector.h"
#include "RichSuggestBox/RichSuggestBox.h"
#include "Segmented/EqualPanel.h"
#include "Segmented/Segmented.h"
#include "Segmented/SegmentedItem.h"
#include "Segmented/SegmentedMarginConverter.h"
#include "SettingsControls/Helpers/StyleExtensions.h"
#include "SettingsControls/SettingsCard/SettingsCard.h"
#include "SettingsControls/SettingsExpander/SettingsExpander.h"
#include "Sizers/ContentSizer/ContentSizer.h"
#include "Sizers/GridSplitter/GridSplitter.h"
#include "Sizers/PropertySizer/PropertySizer.h"
#include "Sizers/SizerBase.h"
#include "StaggeredLayout/StaggeredLayout.h"
#include "StaggeredPanel/StaggeredPanel.h"
#include "SwitchPresenter/Case.h"
#include "SwitchPresenter/SwitchConverter.h"
#include "SwitchPresenter/SwitchPresenter.h"
#include "TabbedCommandBar/TabbedCommandBarItem.h"
#include "TokenizingTextBox/PretokenStringContainer.h"
#include "TokenizingTextBox/TokenizingTextBox.h"
#include "TokenizingTextBox/TokenizingTextBoxItem.h"
#include "UniformGrid/UniformGrid.h"
#include "WrapPanel/WrapPanel.h"
#include "ColorPicker/ColorPickerSlider.h"
#include "ColorPicker/ColorPreviewer.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::CameraPreview::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ColorPicker::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ColorPickerButton::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ConstrainedBox::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::DockPanel::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::HeaderedContentControl::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::HeaderedItemsControl::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::HeaderedTreeView::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ImageCropper::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ImageCropperThumb::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::LayoutTransformControl::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::MetadataControl::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::RadialGauge::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::RangeSelector::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::RichSuggestBox::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::EqualPanel::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::Segmented::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SegmentedItem::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SegmentedMarginConverter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::StyleExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SettingsCard::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SettingsExpander::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::ContentSizer::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::GridSplitter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::PropertySizer::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SizerBase::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::StaggeredLayout::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::StaggeredPanel::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::Case::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SwitchConverter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::SwitchPresenter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::TabbedCommandBarItem::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::PretokenStringContainer::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::TokenizingTextBox::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::TokenizingTextBoxItem::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::UniformGrid::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::implementation::WrapPanel::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::Primitives::implementation::ColorPickerSlider::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Controls::Primitives::implementation::ColorPreviewer::EnsureProperties();
		});
	}
}
