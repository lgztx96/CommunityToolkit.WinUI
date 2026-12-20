#pragma once

#include "RegexStateTrigger.g.h"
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
	struct RegexStateTrigger : ReferenceTracker<RegexStateTrigger, RegexStateTriggerT>
	{
		RegexStateTrigger();

		~RegexStateTrigger();

		static void EnsureProperties();

		winrt::hstring Value() const { return winrt::unbox_value_or<winrt::hstring>(GetValue(ValueProperty()), L""); }
		void Value(winrt::hstring const& value) const { SetValue(ValueProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty ValueProperty;

		winrt::hstring Expression() const { return winrt::unbox_value_or<winrt::hstring>(GetValue(ExpressionProperty()), L""); }
		void Expression(winrt::hstring const& value) const { SetValue(ExpressionProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty ExpressionProperty;

		winrt::XamlToolkit::WinUI::RegexOptions Options() const { return winrt::unbox_value<winrt::XamlToolkit::WinUI::RegexOptions>(GetValue(OptionsProperty())); }
		void Options(winrt::XamlToolkit::WinUI::RegexOptions const& value) const { SetValue(OptionsProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty OptionsProperty;

	private:
		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void UpdateTrigger();

		static std::regex_constants::syntax_option_type ToStdRegexOptions(winrt::XamlToolkit::WinUI::RegexOptions options);
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct RegexStateTrigger : RegexStateTriggerT<RegexStateTrigger, implementation::RegexStateTrigger>
	{
		RegexStateTrigger()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
