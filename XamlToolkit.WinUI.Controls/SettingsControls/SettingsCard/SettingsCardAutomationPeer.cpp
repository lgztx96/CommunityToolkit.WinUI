#include "pch.h"
#include "winrt_module_imports.h"
#include "SettingsCardAutomationPeer.h"
#if __has_include("SettingsCardAutomationPeer.g.cpp")
#include "SettingsCardAutomationPeer.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	SettingsCardAutomationPeer::SettingsCardAutomationPeer(owner_type const& owner)
		: ReferenceTracker(owner)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SettingsCardAutomationPeer::~SettingsCardAutomationPeer()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::AutomationControlType SettingsCardAutomationPeer::GetAutomationControlTypeCore()
	{
		if (auto settingsCard = Owner().try_as<owner_type>(); settingsCard && settingsCard.IsClickEnabled())
		{
			return winrt::AutomationControlType::Button;
		}
		else
		{
			return winrt::AutomationControlType::Group;
		}
	}

	winrt::hstring SettingsCardAutomationPeer::GetClassNameCore()
	{
		return winrt::xaml_typename<owner_type>().Name;
	}

	winrt::hstring SettingsCardAutomationPeer::GetNameCore()
	{
		// We only want to announce the button card name if it is clickable, else it's just a regular card that does not receive focus
		if (auto owner = Owner().try_as<owner_type>(); owner && owner.IsClickEnabled())
		{
			winrt::hstring name = winrt::AutomationProperties::GetName(owner);
			if (!name.empty())
			{
				return name;
			}

			if (auto headerString = owner.Header().try_as<winrt::hstring>())
			{
				winrt::hstring header = headerString.value();
				if (!header.empty())
				{
					return header;
				}
			}
		}

		return base_type::GetNameCore();
	}

	winrt::IInspectable SettingsCardAutomationPeer::GetPatternCore(winrt::PatternInterface const& patternInterface)
	{
		// The Invoke pattern is provided by ButtonAutomationPeer, which clicks the card the same way a pointer or the keyboard does
		// (raising Click and running Command). It is only exposed if the card is clickable.
		if (patternInterface == winrt::PatternInterface::Invoke)
		{
			auto owner = Owner().try_as<owner_type>();
			if (!owner || !owner.IsClickEnabled())
			{
				return nullptr;
			}
		}

		return base_type::GetPatternCore(patternInterface);
	}
}
