#pragma once

#include "TokenizingTextBoxAutomationPeer.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct TokenizingTextBoxAutomationPeer : ReferenceTracker<TokenizingTextBoxAutomationPeer, TokenizingTextBoxAutomationPeerT>
	{
		TokenizingTextBoxAutomationPeer(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox const& owner);

		~TokenizingTextBoxAutomationPeer();

	public:
		bool IsReadOnly() const { return !OwningTokenizingTextBox().IsEnabled(); }

		winrt::hstring Value() const { return OwningTokenizingTextBox().Text(); }
		void SetValue(winrt::hstring const& value);

		winrt::hstring GetClassNameCore();
		winrt::hstring GetNameCore();
		winrt::IInspectable GetPatternCore(winrt::PatternInterface patternInterface);
		winrt::IVector<winrt::AutomationPeer> GetChildrenCore();

	private:
		winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox OwningTokenizingTextBox() const;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TokenizingTextBoxAutomationPeer : TokenizingTextBoxAutomationPeerT<TokenizingTextBoxAutomationPeer, implementation::TokenizingTextBoxAutomationPeer>
	{
	};
}
