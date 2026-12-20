#include "pch.h"
#include "winrt_module_imports.h"
#include "../Marquee/Marquee.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void Marquee::EnsureProperties()
	{
		if (!AutoPlayProperty)
		{
			AutoPlayProperty = winrt::DependencyProperty::Register(
				L"AutoPlay",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!SpeedProperty)
		{
			SpeedProperty = winrt::DependencyProperty::Register(
				L"Speed",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(32.0), &Marquee::PropertyChanged));
		}
		if (!RepeatBehaviorProperty)
		{
			RepeatBehaviorProperty = winrt::DependencyProperty::Register(
				L"RepeatBehavior",
				winrt::xaml_typename<winrt::RepeatBehavior>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::RepeatBehaviorHelper::FromCount(1)), &Marquee::PropertyChanged));
		}
		if (!BehaviorProperty)
		{
			BehaviorProperty = winrt::DependencyProperty::Register(
				L"Behavior",
				winrt::xaml_typename<MarqueeBehavior>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(MarqueeBehavior::Ticker), &Marquee::BehaviorPropertyChanged));
		}
		if (!DirectionProperty)
		{
			DirectionProperty = winrt::DependencyProperty::Register(
				L"Direction",
				winrt::xaml_typename<MarqueeDirection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(MarqueeDirection::Left), &Marquee::DirectionPropertyChanged));
		}
	}
}
