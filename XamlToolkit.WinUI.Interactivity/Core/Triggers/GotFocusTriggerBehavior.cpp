#include "pch.h"
#include "winrt_module_imports.h"
#include "GotFocusTriggerBehavior.h"
#if __has_include("GotFocusTriggerBehavior.g.cpp")
#include "GotFocusTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	GotFocusTriggerBehavior::GotFocusTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	GotFocusTriggerBehavior::~GotFocusTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void GotFocusTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.GotFocus({ this, &GotFocusTriggerBehavior::OnEvent });
	}

	void GotFocusTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.GotFocus(_eventToken);
		_eventToken = {};
	}
}
