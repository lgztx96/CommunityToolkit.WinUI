#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/Triggers/ItemClickTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void ItemClickTriggerBehavior::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		if (!UseClickedItemProperty)
		{
			UseClickedItemProperty = winrt::DependencyProperty::Register(
				L"UseClickedItem",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
	}
}
