#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/BackdropSaturationBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void BackdropSaturationBrush::EnsureProperties()
	{
		if (!SaturationProperty)
		{
			SaturationProperty = winrt::DependencyProperty::Register(
				L"Saturation",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.5), &BackdropSaturationBrush::OnSaturationChanged });
		}
	}
}
