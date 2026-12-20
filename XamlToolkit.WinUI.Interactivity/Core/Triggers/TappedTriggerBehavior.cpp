#include "pch.h"
#include "winrt_module_imports.h"
#include "TappedTriggerBehavior.h"
#if __has_include("TappedTriggerBehavior.g.cpp")
#include "TappedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	TappedTriggerBehavior::TappedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TappedTriggerBehavior::~TappedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void TappedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.Tapped({ this, &TappedTriggerBehavior::OnEvent });
	}

	void TappedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.Tapped(_eventToken);
		_eventToken = {};
	}
}
