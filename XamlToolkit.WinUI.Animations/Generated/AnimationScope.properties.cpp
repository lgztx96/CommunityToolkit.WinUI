#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/AnimationScope.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void AnimationScope::EnsureProperties()
	{
		if (!DelayProperty)
		{
			DelayProperty = winrt::DependencyProperty::Register(
				L"Delay",
				winrt::xaml_typename<winrt::IReference<winrt::TimeSpan>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!DurationProperty)
		{
			DurationProperty = winrt::DependencyProperty::Register(
				L"Duration",
				winrt::xaml_typename<winrt::IReference<winrt::TimeSpan>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!EasingTypeProperty)
		{
			EasingTypeProperty = winrt::DependencyProperty::Register(
				L"EasingType",
				winrt::xaml_typename<winrt::IReference<enum EasingType>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!EasingModeProperty)
		{
			EasingModeProperty = winrt::DependencyProperty::Register(
				L"EasingMode",
				winrt::xaml_typename<winrt::IReference<winrt::EasingMode>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
