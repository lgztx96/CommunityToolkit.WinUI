#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/Triggers/EventTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void EventTriggerBehavior::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		if (!EventNameProperty)
		{
			EventNameProperty = winrt::DependencyProperty::Register(
				L"EventName",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(L"Loaded"), &EventTriggerBehavior::OnEventNameChanged));
		}
		if (!SourceObjectProperty)
		{
			SourceObjectProperty = winrt::DependencyProperty::Register(
				L"SourceObject",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &EventTriggerBehavior::OnSourceObjectChanged));
		}
	}
}
