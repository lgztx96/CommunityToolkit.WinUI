#include "pch.h"
#include "winrt_module_imports.h"
#include "../GradientSlider/GradientSliderThumb.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void GradientSliderThumb::EnsureProperties()
	{
		if (!GradientStopProperty)
		{
			GradientStopProperty = winrt::DependencyProperty::Register(
				L"GradientStop",
				winrt::xaml_typename<winrt::GradientStop>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
