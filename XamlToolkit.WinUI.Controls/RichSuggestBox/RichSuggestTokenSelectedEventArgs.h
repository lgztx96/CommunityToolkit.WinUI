#pragma once

#include "RichSuggestTokenSelectedEventArgs.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Text.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct RichSuggestTokenSelectedEventArgs : RichSuggestTokenSelectedEventArgsT<RichSuggestTokenSelectedEventArgs>
	{
		RichSuggestTokenSelectedEventArgs();

		RichSuggestTokenSelectedEventArgs(winrt::XamlToolkit::WinUI::Controls::RichSuggestToken const& token, winrt::Microsoft::UI::Text::ITextRange const& range);

		~RichSuggestTokenSelectedEventArgs();

		wil::single_threaded_rw_property<winrt::XamlToolkit::WinUI::Controls::RichSuggestToken> Token;

		wil::single_threaded_rw_property<winrt::Microsoft::UI::Text::ITextRange> Range;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct RichSuggestTokenSelectedEventArgs : RichSuggestTokenSelectedEventArgsT<RichSuggestTokenSelectedEventArgs, implementation::RichSuggestTokenSelectedEventArgs>
	{
	};
}
