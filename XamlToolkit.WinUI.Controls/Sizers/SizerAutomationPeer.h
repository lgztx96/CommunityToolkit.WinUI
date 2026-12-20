#pragma once

#include "SizerAutomationPeer.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct SizerAutomationPeer : ReferenceTracker<SizerAutomationPeer, SizerAutomationPeerT>
	{
		SizerAutomationPeer(winrt::XamlToolkit::WinUI::Controls::SizerBase const& owner);

		~SizerAutomationPeer();

		winrt::XamlToolkit::WinUI::Controls::SizerBase OwningSizer() const;

		winrt::hstring GetClassNameCore() const;

		winrt::hstring GetNameCore() const;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct SizerAutomationPeer : SizerAutomationPeerT<SizerAutomationPeer, implementation::SizerAutomationPeer>
	{
	};
}
