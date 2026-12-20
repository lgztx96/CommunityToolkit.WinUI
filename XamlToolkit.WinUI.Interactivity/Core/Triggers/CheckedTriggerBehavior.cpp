#include "pch.h"
#include "winrt_module_imports.h"
#include "CheckedTriggerBehavior.h"
#if __has_include("CheckedTriggerBehavior.g.cpp")
#include "CheckedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	CheckedTriggerBehavior::CheckedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	CheckedTriggerBehavior::~CheckedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void CheckedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source)
	{
		_eventToken = source.Checked({ this, &CheckedTriggerBehavior::OnEvent });
	}

	void CheckedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source)
	{
		source.Checked(_eventToken);
		_eventToken = {};
	}
}
