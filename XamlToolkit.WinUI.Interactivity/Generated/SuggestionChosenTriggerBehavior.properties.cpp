#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/Triggers/SuggestionChosenTriggerBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void SuggestionChosenTriggerBehavior::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		if (!UseSelectedItemProperty)
		{
			UseSelectedItemProperty = winrt::DependencyProperty::Register(
				L"UseSelectedItem",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
	}
}
