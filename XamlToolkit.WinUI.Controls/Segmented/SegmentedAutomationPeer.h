#pragma once

#ifdef __INTELLISENSE__
#include <winrt/Windows.Foundation.h>
#include <winrt/XamlToolkit.WinUI.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#else
import winrt.Microsoft.UI.Xaml.Automation.Peers;
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct SegmentedAutomationPeer :
		public winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewBaseAutomationPeerT<SegmentedAutomationPeer>
	{
		SegmentedAutomationPeer(winrt::XamlToolkit::WinUI::Controls::Segmented const& owner)
			: winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewBaseAutomationPeerT<SegmentedAutomationPeer>(owner)
		{
		}

		winrt::hstring GetClassNameCore() const noexcept 
		{ 
			return winrt::hstring{ winrt::name_of<winrt::XamlToolkit::WinUI::Controls::Segmented>() };
		}

		winrt::Microsoft::UI::Xaml::Automation::Peers::ItemAutomationPeer OnCreateItemAutomationPeer(
			winrt::Windows::Foundation::IInspectable const& item)
		{
			return winrt::Microsoft::UI::Xaml::Automation::Peers::ListViewItemDataAutomationPeer(item, *this);
		}
	};
}