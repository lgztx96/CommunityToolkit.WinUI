#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/BackdropSepiaBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void BackdropSepiaBrush::EnsureProperties()
	{
		if (!IntensityProperty)
		{
			IntensityProperty = winrt::DependencyProperty::Register(
				L"Intensity",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.5), &BackdropSepiaBrush::OnIntensityChanged });
		}
	}
}
