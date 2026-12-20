#include "pch.h"
#include "winrt_module_imports.h"
#include "ClickTriggerBehavior.h"
#if __has_include("ClickTriggerBehavior.g.cpp")
#include "ClickTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ClickTriggerBehavior::ClickTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ClickTriggerBehavior::~ClickTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void ClickTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ButtonBase const& source)
	{
		_eventToken = source.Click({ this, &ClickTriggerBehavior::OnEvent });
	}

	void ClickTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ButtonBase const& source)
	{
		source.Click(_eventToken);
		_eventToken = {};
	}
}
