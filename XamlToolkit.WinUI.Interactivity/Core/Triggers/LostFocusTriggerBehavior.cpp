#include "pch.h"
#include "winrt_module_imports.h"
#include "LostFocusTriggerBehavior.h"
#if __has_include("LostFocusTriggerBehavior.g.cpp")
#include "LostFocusTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	LostFocusTriggerBehavior::LostFocusTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	LostFocusTriggerBehavior::~LostFocusTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void LostFocusTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.LostFocus({ this, &LostFocusTriggerBehavior::OnEvent });
	}

	void LostFocusTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.LostFocus(_eventToken);
		_eventToken = {};
	}
}
