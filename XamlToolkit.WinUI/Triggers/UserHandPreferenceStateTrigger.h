#pragma once


#include "UserHandPreferenceStateTrigger.g.h"
#include <microsoft.ui.xaml.hosting.referencetracker.h>

#if defined(__MINGW32__)
#ifndef XTK_REFERENCE_TRACKER_EXTENSION_UUID
#define XTK_REFERENCE_TRACKER_EXTENSION_UUID
__CRT_UUID_DECL(IReferenceTrackerExtension,
	0x4e897caa, 0x59d5, 0x4613, 0x8f, 0x8c, 0xf7, 0xeb, 0xd1, 0xf3, 0x99, 0xb0)
#endif
#endif
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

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
	struct UserHandPreferenceStateTrigger : UserHandPreferenceStateTriggerT<UserHandPreferenceStateTrigger, ::IReferenceTrackerExtension>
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
