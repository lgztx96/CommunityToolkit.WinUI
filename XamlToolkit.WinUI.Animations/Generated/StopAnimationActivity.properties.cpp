#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/Activities/StopAnimationActivity.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void StopAnimationActivity::EnsureProperties()
	{
		if (!AnimationProperty)
		{
			AnimationProperty = winrt::DependencyProperty::Register(
				L"Animation",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::AnimationSet>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!TargetObjectProperty)
		{
			TargetObjectProperty = winrt::DependencyProperty::Register(
				L"TargetObject",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
