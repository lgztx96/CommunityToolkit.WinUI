#include "pch.h"
#include "winrt_module_imports.h"
#include "SizerAutomationPeer.h"
#if __has_include("SizerAutomationPeer.g.cpp")
#include "SizerAutomationPeer.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	SizerAutomationPeer::SizerAutomationPeer(winrt::XamlToolkit::WinUI::Controls::SizerBase const& owner)
		: SizerAutomationPeerT<SizerAutomationPeer>(owner)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SizerAutomationPeer::~SizerAutomationPeer()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	using owner_type = winrt::XamlToolkit::WinUI::Controls::SizerBase;

	owner_type SizerAutomationPeer::OwningSizer() const
	{
		return Owner().try_as<owner_type>();
	}

	winrt::hstring SizerAutomationPeer::GetClassNameCore() const
	{
		return winrt::get_class_name(OwningSizer());
	}

	winrt::hstring SizerAutomationPeer::GetNameCore() const
	{
		winrt::hstring name = winrt::AutomationProperties::GetName(OwningSizer());
		if (!name.empty())
		{
			return name;
		}

		name = winrt::get_class_name(OwningSizer());
		if (!name.empty())
		{
			return name;
		}

		name = base_type::GetNameCore();
		if (!name.empty())
		{
			return name;
		}

		return {};
	}
}
