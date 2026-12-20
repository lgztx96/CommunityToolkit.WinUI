#include "pch.h"
#include "winrt_module_imports.h"
#include "SelectionChangedTriggerBehavior.h"
#if __has_include("SelectionChangedTriggerBehavior.g.cpp")
#include "SelectionChangedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	SelectionChangedTriggerBehavior::SelectionChangedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SelectionChangedTriggerBehavior::~SelectionChangedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void SelectionChangedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::Selector const& source)
	{
		_eventToken = source.SelectionChanged({ this, &SelectionChangedTriggerBehavior::OnEvent });
	}

	void SelectionChangedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::Selector const& source)
	{
		source.SelectionChanged(_eventToken);
		_eventToken = {};
	}
}
