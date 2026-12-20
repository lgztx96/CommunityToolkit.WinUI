#include "pch.h"
#include "winrt_module_imports.h"
#include "../GradientSlider/GradientSlider.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void GradientSlider::EnsureProperties()
	{
		if (!GradientStopsProperty)
		{
			GradientStopsProperty = winrt::DependencyProperty::Register(
				L"GradientStops",
				winrt::xaml_typename<winrt::GradientStopCollection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &GradientSlider::GradientStopsChangedCallback));
		}
		if (!IsAddStopsEnabledProperty)
		{
			IsAddStopsEnabledProperty = winrt::DependencyProperty::Register(
				L"IsAddStopsEnabled",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true)));
		}
	}
}
