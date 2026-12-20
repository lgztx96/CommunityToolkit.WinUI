#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerMovedTriggerBehavior.h"
#if __has_include("PointerMovedTriggerBehavior.g.cpp")
#include "PointerMovedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerMovedTriggerBehavior::PointerMovedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerMovedTriggerBehavior::~PointerMovedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerMovedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerMoved({ this, &PointerMovedTriggerBehavior::OnEvent });
	}

	void PointerMovedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerMoved(_eventToken);
		_eventToken = {};
	}
}
