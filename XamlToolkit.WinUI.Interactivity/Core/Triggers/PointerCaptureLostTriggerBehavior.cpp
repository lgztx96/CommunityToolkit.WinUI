#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerCaptureLostTriggerBehavior.h"
#if __has_include("PointerCaptureLostTriggerBehavior.g.cpp")
#include "PointerCaptureLostTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerCaptureLostTriggerBehavior::PointerCaptureLostTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerCaptureLostTriggerBehavior::~PointerCaptureLostTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerCaptureLostTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerCaptureLost({ this, &PointerCaptureLostTriggerBehavior::OnEvent });
	}

	void PointerCaptureLostTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerCaptureLost(_eventToken);
		_eventToken = {};
	}
}
