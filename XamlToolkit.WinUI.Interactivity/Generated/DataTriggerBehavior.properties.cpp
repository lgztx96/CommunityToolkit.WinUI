#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/Triggers/DataTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void DataTriggerBehavior::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		if (!BindingProperty)
		{
			BindingProperty = winrt::DependencyProperty::Register(
				L"Binding",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &DataTriggerBehavior::OnValueChanged));
		}
		if (!ComparisonConditionProperty)
		{
			ComparisonConditionProperty = winrt::DependencyProperty::Register(
				L"ComparisonCondition",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::ComparisonConditionType>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::Interactivity::ComparisonConditionType::Equal), &DataTriggerBehavior::OnValueChanged));
		}
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &DataTriggerBehavior::OnValueChanged));
		}
	}
}
