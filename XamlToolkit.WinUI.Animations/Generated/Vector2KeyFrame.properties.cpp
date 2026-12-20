#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/KeyFrames/Vector2KeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Vector2KeyFrame::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
