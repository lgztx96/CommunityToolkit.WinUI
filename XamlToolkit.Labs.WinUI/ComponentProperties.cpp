#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "Adorners/AdornerDecorator.h"
#include "Adorners/AdornerLayer.h"
#include "Adorners/ResizeElement/Thumb/ResizeThumb.h"
#include "ColorAnalyzer/ColorPaletteSampler/ColorPaletteSampler.h"
#include "ColorAnalyzer/ColorSources/StreamColorSource.h"
#include "ColorAnalyzer/ColorSources/UIColorSource.h"
#include "ColorAnalyzer/ColorSources/UrlColorSource.h"
#include "ColorAnalyzer/ContrastHelper/ContrastHelper.h"
#include "ColorAnalyzer/PaletteSelectors/ColorPaletteSelector.h"
#include "DataTable/DataColumn.h"
#include "DataTable/DataTable.h"
#include "GradientSlider/GradientSlider.h"
#include "GradientSlider/GradientSliderThumb.h"
#include "Marquee/Marquee.h"
#include "OpacityMaskView/OpacityMaskView.h"
#include "Ribbon/Ribbon.h"
#include "Ribbon/RibbonCollapsibleGroup.h"
#include "Ribbon/RibbonGroup.h"
#include "Shimmer/Shimmer.h"
#include "Styles/NavigationViewItemAttach.h"
#include "TokenView/TokenItem.h"
#include "TokenView/TokenView.h"
#include "TransitionHelper/ReverseTransitionAction.h"
#include "TransitionHelper/StartTransitionAction.h"
#include "TransitionHelper/TransitionHelper.h"
#include "WrapPanel2/WrapPanel2.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::AdornerDecorator::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::AdornerLayer::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::ResizeThumb::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::ColorPaletteSampler::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::StreamColorSource::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::UIColorSource::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::UrlColorSource::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::ContrastHelper::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::ColorPaletteSelector::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::DataColumn::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::DataTable::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::GradientSlider::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::GradientSliderThumb::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::Marquee::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::OpacityMaskView::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::Ribbon::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::RibbonCollapsibleGroup::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::RibbonGroup::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::Shimmer::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::NavigationViewItemAttach::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::TokenItem::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::TokenView::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::ReverseTransitionAction::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::StartTransitionAction::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::TransitionHelper::EnsureProperties();
			::winrt::XamlToolkit::Labs::WinUI::implementation::WrapPanel2::EnsureProperties();
		});
	}
}
