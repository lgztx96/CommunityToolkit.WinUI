#pragma once

#include "SettingsExpanderAutomationPeer.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct SettingsExpanderAutomationPeer : ReferenceTracker<SettingsExpanderAutomationPeer, SettingsExpanderAutomationPeerT>
	{
		using owner_type = winrt::XamlToolkit::WinUI::Controls::SettingsExpander;

		SettingsExpanderAutomationPeer();

		SettingsExpanderAutomationPeer(owner_type const& owner);

		~SettingsExpanderAutomationPeer();

		winrt::AutomationControlType GetAutomationControlTypeCore();

		winrt::hstring GetClassNameCore();

		winrt::hstring GetNameCore();

		void RaiseExpandedChangedEvent(bool newValue);
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct SettingsExpanderAutomationPeer : SettingsExpanderAutomationPeerT<SettingsExpanderAutomationPeer, implementation::SettingsExpanderAutomationPeer>
	{
	};
}
