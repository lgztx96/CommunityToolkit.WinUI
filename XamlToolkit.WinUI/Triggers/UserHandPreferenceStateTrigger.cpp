#include "pch.h"
#include "winrt_module_imports.h"
#include "UserHandPreferenceStateTrigger.h"
#if __has_include("UserHandPreferenceStateTrigger.g.cpp")
#include "UserHandPreferenceStateTrigger.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.UI.ViewManagement.h>
#endif

namespace winrt::XamlToolkit::WinUI::implementation
{
	const wil::single_threaded_property<winrt::DependencyProperty> UserHandPreferenceStateTrigger::HandPreferenceProperty =
		winrt::DependencyProperty::Register(
			L"HandPreference",
			winrt::xaml_typename<winrt::HandPreference>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(winrt::HandPreference::RightHanded), &UserHandPreferenceStateTrigger::OnHandPreferencePropertyChanged));

	UserHandPreferenceStateTrigger::UserHandPreferenceStateTrigger()
	{
		winrt::UISettings settings;
		_handPreference = settings.HandPreference();

		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	UserHandPreferenceStateTrigger::~UserHandPreferenceStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void UserHandPreferenceStateTrigger::OnHandPreferencePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
	{
		auto obj = d.as<class_type>();
		auto self = winrt::get_self<UserHandPreferenceStateTrigger>(obj);
		auto val = winrt::unbox_value<winrt::HandPreference>(e.NewValue());

		self->SetActive(self->_handPreference == val);
	}
}
