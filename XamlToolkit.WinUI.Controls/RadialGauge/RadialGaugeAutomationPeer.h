#pragma once

#include "RadialGaugeAutomationPeer.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	using owner_type = winrt::XamlToolkit::WinUI::Controls::RadialGauge;

	struct RadialGaugeAutomationPeer : ReferenceTracker<RadialGaugeAutomationPeer, RadialGaugeAutomationPeerT>
	{
		RadialGaugeAutomationPeer(owner_type const& owner);

		~RadialGaugeAutomationPeer();

		bool IsReadOnly() { return !Owner().as<owner_type>().IsInteractive(); }

		double LargeChange() { return Owner().as<owner_type>().StepSize(); }

		double Maximum() { return Owner().as<owner_type>().Maximum(); }

		double Minimum() { return Owner().as<owner_type>().Minimum(); }

		double SmallChange() { return Owner().as<owner_type>().StepSize(); }

		double Value() { return Owner().as<owner_type>().Value(); }

		void SetValue(double value);

		winrt::IVector<winrt::AutomationPeer> GetChildrenCore();

		winrt::hstring GetNameCore();

		winrt::IInspectable GetPatternCore(winrt::PatternInterface patternInterface);

		winrt::AutomationControlType GetAutomationControlTypeCore();

		void RaiseValueChangedEvent(double oldValue, double newValue);
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct RadialGaugeAutomationPeer : RadialGaugeAutomationPeerT<RadialGaugeAutomationPeer, implementation::RadialGaugeAutomationPeer>
	{
	};
}
