#include "pch.h"
#include "winrt_module_imports.h"
#include "ManipulationStartedTriggerBehavior.h"
#if __has_include("ManipulationStartedTriggerBehavior.g.cpp")
#include "ManipulationStartedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ManipulationStartedTriggerBehavior::ManipulationStartedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ManipulationStartedTriggerBehavior::~ManipulationStartedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void ManipulationStartedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.ManipulationStarted({ this, &ManipulationStartedTriggerBehavior::OnEvent });
	}

	void ManipulationStartedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.ManipulationStarted(_eventToken);
		_eventToken = {};
	}
}
