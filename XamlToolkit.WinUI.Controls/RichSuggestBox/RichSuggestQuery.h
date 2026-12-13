#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Text.h>
#include <optional>
#include <stop_token>
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct RichSuggestQuery
	{
		RichSuggestQuery() = default;

		std::optional<winrt::hstring> Prefix;

		std::optional<winrt::hstring> QueryText;

		winrt::Microsoft::UI::Text::ITextRange Range{ nullptr };

		std::optional<std::stop_source> CancellationTokenSource;
	};
}
