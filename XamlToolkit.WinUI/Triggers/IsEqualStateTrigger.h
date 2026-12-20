#pragma once

#include "IsEqualStateTrigger.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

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
	struct IsEqualStateTrigger : ReferenceTracker<IsEqualStateTrigger, IsEqualStateTriggerT>
	{
		IsEqualStateTrigger();

		~IsEqualStateTrigger();

		static void EnsureProperties();

		void UpdateTrigger();

		winrt::IInspectable Value() const { return GetValue(ValueProperty()); }
		void Value(winrt::IInspectable const& value) const { SetValue(ValueProperty(), value); }

		static GlobalDependencyProperty ValueProperty;

		winrt::IInspectable To() const { return GetValue(ToProperty()); }
		void To(winrt::IInspectable const& value) const { SetValue(ToProperty(), value); }

		static GlobalDependencyProperty ToProperty;

		static bool AreValuesEqual(winrt::IInspectable const& value1, winrt::IInspectable const& value2, bool convertType);

	private:
		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct IsEqualStateTrigger : IsEqualStateTriggerT<IsEqualStateTrigger, implementation::IsEqualStateTrigger>
	{
		IsEqualStateTrigger()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
