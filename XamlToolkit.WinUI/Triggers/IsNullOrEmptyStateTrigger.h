#pragma once


#include "IsNullOrEmptyStateTrigger.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct IsNullOrEmptyStateTrigger : ReferenceTracker<IsNullOrEmptyStateTrigger, IsNullOrEmptyStateTriggerT>
	{
		static void EnsureProperties();

		IsNullOrEmptyStateTrigger();

		~IsNullOrEmptyStateTrigger();

		winrt::IInspectable Value() const { return GetValue(ValueProperty()); }
		void Value(winrt::IInspectable const& value) const { SetValue(ValueProperty(), value); }

		static GlobalDependencyProperty ValueProperty;

	private:
		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void UpdateTrigger();

		static bool IsNullOrEmpty(winrt::IInspectable const& val);

		winrt::event_token _containerChangedToken{ 0 };
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct IsNullOrEmptyStateTrigger : IsNullOrEmptyStateTriggerT<IsNullOrEmptyStateTrigger, implementation::IsNullOrEmptyStateTrigger>
	{
		IsNullOrEmptyStateTrigger()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
