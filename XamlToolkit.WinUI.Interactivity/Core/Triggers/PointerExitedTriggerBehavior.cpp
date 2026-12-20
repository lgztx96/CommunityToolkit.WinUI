#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerExitedTriggerBehavior.h"
#if __has_include("PointerExitedTriggerBehavior.g.cpp")
#include "PointerExitedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerExitedTriggerBehavior::PointerExitedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerExitedTriggerBehavior::~PointerExitedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerExitedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerExited({ this, &PointerExitedTriggerBehavior::OnEvent });
	}

	void PointerExitedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerExited(_eventToken);
		_eventToken = {};
	}
}
