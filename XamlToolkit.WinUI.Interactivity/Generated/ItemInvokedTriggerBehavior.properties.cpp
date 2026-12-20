#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/Triggers/ItemInvokedTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void ItemInvokedTriggerBehavior::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		if (!UseInvokedItemProperty)
		{
			UseInvokedItemProperty = winrt::DependencyProperty::Register(
				L"UseInvokedItem",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
	}
}
