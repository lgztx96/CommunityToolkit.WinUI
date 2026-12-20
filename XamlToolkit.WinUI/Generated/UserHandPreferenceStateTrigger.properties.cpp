#include "pch.h"
#include "winrt_module_imports.h"
#include "../Triggers/UserHandPreferenceStateTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void UserHandPreferenceStateTrigger::EnsureProperties()
	{
		if (!HandPreferenceProperty)
		{
			HandPreferenceProperty = winrt::DependencyProperty::Register(
				L"HandPreference",
				winrt::xaml_typename<winrt::HandPreference>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::HandPreference::RightHanded), &UserHandPreferenceStateTrigger::OnHandPreferencePropertyChanged));
		}
	}
}
