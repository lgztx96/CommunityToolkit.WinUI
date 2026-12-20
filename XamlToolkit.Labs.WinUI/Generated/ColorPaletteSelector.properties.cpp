#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/PaletteSelectors/ColorPaletteSelector.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void ColorPaletteSelector::EnsureProperties()
	{
		if (!SelectedColorsProperty)
		{
			SelectedColorsProperty = winrt::DependencyProperty::Register(
				L"SelectedColors",
				winrt::xaml_typename<winrt::IVector<winrt::Color>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!MinColorCountProperty)
		{
			MinColorCountProperty = winrt::DependencyProperty::Register(
				L"MinColorCount",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1), &ColorPaletteSelector::OnMinColorCountChanged });
		}
	}
}
