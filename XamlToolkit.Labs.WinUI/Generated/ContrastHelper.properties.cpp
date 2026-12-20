#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/ContrastHelper/ContrastHelper.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void ContrastHelper::EnsureProperties()
	{
		if (!OpponentProperty)
		{
			OpponentProperty = winrt::DependencyProperty::RegisterAttached(
				L"Opponent",
				winrt::xaml_typename<winrt::Color>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Microsoft::UI::Colors::Transparent()), &ContrastHelper::OnOpponentChanged });
		}
		if (!MinRatioProperty)
		{
			MinRatioProperty = winrt::DependencyProperty::RegisterAttached(
				L"MinRatio",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value(21.0), &ContrastHelper::OnMinRatioChanged });
		}
		if (!ContrastRatioProperty)
		{
			ContrastRatioProperty = winrt::DependencyProperty::RegisterAttached(
				L"ContrastRatio",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0) });
		}
		if (!OriginalColorProperty)
		{
			OriginalColorProperty = winrt::DependencyProperty::RegisterAttached(
				L"OriginalColor",
				winrt::xaml_typename<Windows::UI::Color>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value(Windows::UI::Colors::Transparent()) });
		}
		if (!OriginalContrastRatioProperty)
		{
			OriginalContrastRatioProperty = winrt::DependencyProperty::RegisterAttached(
				L"OriginalContrastRatio",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0) });
		}
		if (!CallbackObjectProperty)
		{
			CallbackObjectProperty = winrt::DependencyProperty::RegisterAttached(
				L"CallbackObject",
				winrt::xaml_typename<winrt::DependencyObject>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!CallbackProperty)
		{
			CallbackProperty = winrt::DependencyProperty::RegisterAttached(
				L"Callback",
				winrt::xaml_typename<int64_t>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::ContrastHelper>(),
				winrt::PropertyMetadata{ winrt::box_value<int64_t>(0) });
		}
	}
}
