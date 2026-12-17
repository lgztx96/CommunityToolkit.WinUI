#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <string>
#endif
#include "RadialGaugeAutomationPeer.h"
#if __has_include("RadialGaugeAutomationPeer.g.cpp")
#include "RadialGaugeAutomationPeer.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	RadialGaugeAutomationPeer::RadialGaugeAutomationPeer(owner_type const& owner)
		: RadialGaugeAutomationPeerT<RadialGaugeAutomationPeer>(owner)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RadialGaugeAutomationPeer::~RadialGaugeAutomationPeer()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void RadialGaugeAutomationPeer::SetValue(double value)
	{
		Owner().as<owner_type>().Value(value);
	}

	winrt::IVector<winrt::AutomationPeer> RadialGaugeAutomationPeer::GetChildrenCore()
	{
		return nullptr;
	}

	winrt::hstring RadialGaugeAutomationPeer::GetNameCore()
	{
		auto gauge = Owner().as<owner_type>();
		auto unit = gauge.Unit();
		std::wstring result = L"radial gauge. ";
		if (unit.empty() || std::all_of(unit.begin(), unit.end(), iswspace))
		{
			result += L"no unit specified, ";
		}
		else
		{
			result += L"unit " + std::wstring(unit) + L", ";
		}
		result += std::to_wstring(Value());
		return winrt::hstring(result);
	}

	winrt::IInspectable RadialGaugeAutomationPeer::GetPatternCore(winrt::PatternInterface patternInterface)
	{
		if (patternInterface == winrt::PatternInterface::RangeValue)
		{
			// Expose RangeValue properties.
			return *this;
		}

		return base_type::GetPatternCore(patternInterface);
	}

	winrt::AutomationControlType RadialGaugeAutomationPeer::GetAutomationControlTypeCore()
	{
		return winrt::AutomationControlType::Custom;
	}

	void RadialGaugeAutomationPeer::RaiseValueChangedEvent(double oldValue, double newValue)
	{
		RaisePropertyChangedEvent(winrt::RangeValuePatternIdentifiers::ValueProperty(), winrt::PropertyValue::CreateDouble(oldValue), PropertyValue::CreateDouble(newValue));
	}
}
