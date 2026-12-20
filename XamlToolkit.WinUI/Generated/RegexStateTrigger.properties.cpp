#include "pch.h"
#include "winrt_module_imports.h"
#include "../Triggers/RegexStateTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void RegexStateTrigger::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &RegexStateTrigger::OnValuePropertyChanged));
		}
		if (!ExpressionProperty)
		{
			ExpressionProperty = winrt::DependencyProperty::Register(
				L"Expression",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &RegexStateTrigger::OnValuePropertyChanged));
		}
		if (!OptionsProperty)
		{
			OptionsProperty = winrt::DependencyProperty::Register(
				L"Options",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::RegexOptions>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::RegexOptions::None), &RegexStateTrigger::OnValuePropertyChanged));
		}
	}
}
