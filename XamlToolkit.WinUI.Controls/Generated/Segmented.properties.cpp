#include "pch.h"
#include "winrt_module_imports.h"
#include "../Segmented/Segmented.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void Segmented::EnsureProperties()
	{
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Microsoft::UI::Xaml::Controls::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{
					winrt::box_value(winrt::Microsoft::UI::Xaml::Controls::Orientation::Horizontal),
					&Segmented::OnOrientationChanged });
		}
	}
}
