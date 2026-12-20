#include "pch.h"
#include "winrt_module_imports.h"
#include "../Keyboard/KeyDownTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void KeyDownTriggerBehavior::EnsureProperties()
	{
		if (!KeyProperty)
		{
			KeyProperty = winrt::DependencyProperty::Register(
				L"Key",
				winrt::xaml_typename<winrt::VirtualKey>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::VirtualKey::None)));
		}
		if (!ModifiersProperty)
		{
			ModifiersProperty = winrt::DependencyProperty::Register(
				L"Modifiers",
				winrt::xaml_typename<winrt::VirtualKeyModifiers>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::VirtualKeyModifiers::None)));
		}
		if (!ModifiersEnabledProperty)
		{
			ModifiersEnabledProperty = winrt::DependencyProperty::Register(
				L"ModifiersEnabled",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!HandledEventsTooProperty)
		{
			HandledEventsTooProperty = winrt::DependencyProperty::Register(
				L"HandledEventsToo",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true)));
		}
	}
}
