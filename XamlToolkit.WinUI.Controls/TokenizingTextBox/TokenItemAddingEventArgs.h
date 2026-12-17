#pragma once

#include "TokenItemAddingEventArgs.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct TokenItemAddingEventArgs : TokenItemAddingEventArgsT<TokenItemAddingEventArgs>, winrt::deferrable_event_args<TokenItemAddingEventArgs>
	{
		TokenItemAddingEventArgs();

		TokenItemAddingEventArgs(winrt::hstring const& token);

		~TokenItemAddingEventArgs();

		wil::single_threaded_rw_property<winrt::hstring> TokenText;

		wil::single_threaded_rw_property<winrt::Windows::Foundation::IInspectable> Item;

		wil::single_threaded_rw_property<bool> Cancel;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TokenItemAddingEventArgs : TokenItemAddingEventArgsT<TokenItemAddingEventArgs, implementation::TokenItemAddingEventArgs>
	{
	};
}
