#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/Abstract/KeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void KeyFrame::EnsureProperties()
	{
		if (!KeyProperty)
		{
			KeyProperty = winrt::DependencyProperty::Register(
				L"Key",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0) });
		}
		if (!ExpressionProperty)
		{
			ExpressionProperty = winrt::DependencyProperty::Register(
				L"Expression",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!EasingTypeProperty)
		{
			EasingTypeProperty = winrt::DependencyProperty::Register(
				L"EasingType",
				winrt::xaml_typename<winrt::IReference<enum EasingType>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!EasingModeProperty)
		{
			EasingModeProperty = winrt::DependencyProperty::Register(
				L"EasingMode",
				winrt::xaml_typename<winrt::IReference<winrt::EasingMode>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
