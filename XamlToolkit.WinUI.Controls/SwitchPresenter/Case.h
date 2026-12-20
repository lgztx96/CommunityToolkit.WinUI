#pragma once

#include "Case.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct Case : ReferenceTracker<Case, CaseT>
	{
		Case();

		~Case();

		static void EnsureProperties();

		winrt::Windows::Foundation::IInspectable Content() const
		{
			return GetValue(ContentProperty());
		}

		void Content(winrt::Windows::Foundation::IInspectable const& value)
		{
			SetValue(ContentProperty(), value);
		}

		static inline GlobalDependencyProperty ContentProperty;

		bool IsDefault() const
		{
			return winrt::unbox_value<bool>(GetValue(IsDefaultProperty()));
		}

		void IsDefault(bool value)
		{
			SetValue(IsDefaultProperty(), winrt::box_value(value));
		}

		static inline GlobalDependencyProperty IsDefaultProperty;

		winrt::Windows::Foundation::IInspectable Value() const
		{
			return GetValue(ValueProperty());
		}

		void Value(winrt::Windows::Foundation::IInspectable const& value)
		{
			SetValue(ValueProperty(), value);
		}

		static inline GlobalDependencyProperty ValueProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct Case : CaseT<Case, implementation::Case>
	{
		Case()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
