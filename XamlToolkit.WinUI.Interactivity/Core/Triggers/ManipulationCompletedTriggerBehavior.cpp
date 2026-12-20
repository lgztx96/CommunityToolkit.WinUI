#include "pch.h"
#include "winrt_module_imports.h"
#include "ManipulationCompletedTriggerBehavior.h"
#if __has_include("ManipulationCompletedTriggerBehavior.g.cpp")
#include "ManipulationCompletedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ManipulationCompletedTriggerBehavior::ManipulationCompletedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ManipulationCompletedTriggerBehavior::~ManipulationCompletedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void ManipulationCompletedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.ManipulationCompleted({ this, &ManipulationCompletedTriggerBehavior::OnEvent });
	}

	void ManipulationCompletedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.ManipulationCompleted(_eventToken);
		_eventToken = {};
	}
}
