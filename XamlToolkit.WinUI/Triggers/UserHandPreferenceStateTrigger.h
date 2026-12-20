#pragma once


#include "UserHandPreferenceStateTrigger.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::UI::ViewManagement;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct UserHandPreferenceStateTrigger : ReferenceTracker<UserHandPreferenceStateTrigger, UserHandPreferenceStateTriggerT>
	{
		UserHandPreferenceStateTrigger();

		~UserHandPreferenceStateTrigger();

		static void EnsureProperties();

		winrt::HandPreference HandPreference() const { return winrt::unbox_value<winrt::HandPreference>(GetValue(HandPreferenceProperty())); }
		void HandPreference(winrt::HandPreference const& value) const { SetValue(HandPreferenceProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty HandPreferenceProperty;

	private:
		static void OnHandPreferencePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		winrt::HandPreference _handPreference;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct UserHandPreferenceStateTrigger : UserHandPreferenceStateTriggerT<UserHandPreferenceStateTrigger, implementation::UserHandPreferenceStateTrigger>
	{
		UserHandPreferenceStateTrigger()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
