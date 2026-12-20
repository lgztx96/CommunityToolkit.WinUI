#include "pch.h"
#include "winrt_module_imports.h"
#include "../Triggers/ControlSizeTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void ControlSizeTrigger::EnsureProperties()
	{
		if (!CanTriggerProperty)
		{
			CanTriggerProperty = winrt::DependencyProperty::Register(
				L"CanTrigger",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ControlSizeTrigger::OnValuePropertyChanged));
		}
		if (!MaxWidthProperty)
		{
			MaxWidthProperty = winrt::DependencyProperty::Register(
				L"MaxWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(std::numeric_limits<double>::infinity()), &ControlSizeTrigger::OnValuePropertyChanged));
		}
		if (!MinWidthProperty)
		{
			MinWidthProperty = winrt::DependencyProperty::Register(
				L"MinWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &ControlSizeTrigger::OnValuePropertyChanged));
		}
		if (!MaxHeightProperty)
		{
			MaxHeightProperty = winrt::DependencyProperty::Register(
				L"MaxHeight",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(std::numeric_limits<double>::infinity()), &ControlSizeTrigger::OnValuePropertyChanged));
		}
		if (!MinHeightProperty)
		{
			MinHeightProperty = winrt::DependencyProperty::Register(
				L"MinHeight",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &ControlSizeTrigger::OnValuePropertyChanged));
		}
		if (!TargetElementProperty)
		{
			TargetElementProperty = winrt::DependencyProperty::Register(
				L"TargetElement",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ControlSizeTrigger::OnTargetElementPropertyChanged));
		}
	}
}
