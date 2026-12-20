#include "pch.h"
#include "winrt_module_imports.h"
#include "../Triggers/IsEqualStateTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void IsEqualStateTrigger::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &IsEqualStateTrigger::OnValuePropertyChanged));
		}
		if (!ToProperty)
		{
			ToProperty = winrt::DependencyProperty::Register(
				L"To",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &IsEqualStateTrigger::OnValuePropertyChanged));
		}
	}
}
