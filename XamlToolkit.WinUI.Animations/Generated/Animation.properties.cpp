#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/Abstract/Animation.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Animation::EnsureProperties()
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
				winrt::xaml_typename<winrt::IReference<winrt::XamlToolkit::WinUI::Animations::EasingType>>(),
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
		if (!RepeatProperty)
		{
			RepeatProperty = winrt::DependencyProperty::Register(
				L"Repeat",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::RepeatOption>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(RepeatOptionHelper::Once())));
		}
		if (!DelayBehaviorProperty)
		{
			DelayBehaviorProperty = winrt::DependencyProperty::Register(
				L"DelayBehavior",
				winrt::xaml_typename<winrt::AnimationDelayBehavior>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::AnimationDelayBehavior::SetInitialValueBeforeDelay)));
		}
	}
}
