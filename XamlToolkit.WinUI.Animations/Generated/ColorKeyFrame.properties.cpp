#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/KeyFrames/ColorKeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void ColorKeyFrame::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IReference<winrt::Color>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
