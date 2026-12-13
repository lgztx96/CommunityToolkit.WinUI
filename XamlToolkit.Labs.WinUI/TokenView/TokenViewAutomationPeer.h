#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/XamlToolkit.Labs.WinUI.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#endif

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct TokenViewAutomationPeer : public winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewBaseAutomationPeerT<TokenViewAutomationPeer>
	{
		TokenViewAutomationPeer(winrt::XamlToolkit::Labs::WinUI::TokenView const& owner)
			: winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewBaseAutomationPeerT<TokenViewAutomationPeer>(owner)
		{
		}

		winrt::hstring GetClassNameCore() const noexcept
		{
			return L"TokenView";
		}

		winrt::Microsoft::UI::Xaml::Automation::Peers::ItemAutomationPeer OnCreateItemAutomationPeer(
			winrt::Windows::Foundation::IInspectable const& item)
		{
			return winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewItemDataAutomationPeer(item, *this);
		}
	};
}