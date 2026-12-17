#include "pch.h"
#include "winrt_module_imports.h"
#include "SettingsExpanderItemStyleSelector.h"
#if __has_include("SettingsExpanderItemStyleSelector.g.cpp")
#include "SettingsExpanderItemStyleSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	SettingsExpanderItemStyleSelector::SettingsExpanderItemStyleSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SettingsExpanderItemStyleSelector::~SettingsExpanderItemStyleSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::Style SettingsExpanderItemStyleSelector::SelectStyleCore(
		[[maybe_unused]] winrt::IInspectable const& item, winrt::DependencyObject const& container)
	{
		if (auto card = container.try_as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(); card && card.IsClickEnabled())
		{
			return ClickableStyle;
		}
		else
		{
			return DefaultStyle;
		}
	}
}
