#pragma once

#include "IsEqualStateTrigger.g.h"
#include <microsoft.ui.xaml.hosting.referencetracker.h>

#if defined(__MINGW32__)
#ifndef XTK_REFERENCE_TRACKER_EXTENSION_UUID
#define XTK_REFERENCE_TRACKER_EXTENSION_UUID
__CRT_UUID_DECL(IReferenceTrackerExtension,
	0x4e897caa, 0x59d5, 0x4613, 0x8f, 0x8c, 0xf7, 0xeb, 0xd1, 0xf3, 0x99, 0xb0)
#endif
#endif

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct IsEqualStateTrigger : IsEqualStateTriggerT<IsEqualStateTrigger, ::IReferenceTrackerExtension>
	{
		IsEqualStateTrigger();

		~IsEqualStateTrigger();

		void UpdateTrigger();

		winrt::IInspectable Value() const { return GetValue(ValueProperty()); }
		void Value(winrt::IInspectable const& value) const { SetValue(ValueProperty(), value); }

		static const wil::single_threaded_property<winrt::DependencyProperty> ValueProperty;

		winrt::IInspectable To() const { return GetValue(ToProperty()); }
		void To(winrt::IInspectable const& value) const { SetValue(ToProperty(), value); }

		static const wil::single_threaded_property<winrt::DependencyProperty> ToProperty;

		static bool AreValuesEqual(winrt::IInspectable const& value1, winrt::IInspectable const& value2, bool convertType);

	private:
		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct IsEqualStateTrigger : IsEqualStateTriggerT<IsEqualStateTrigger, implementation::IsEqualStateTrigger>
	{
	};
}
