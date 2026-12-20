#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerEnteredTriggerBehavior.h"
#if __has_include("PointerEnteredTriggerBehavior.g.cpp")
#include "PointerEnteredTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerEnteredTriggerBehavior::PointerEnteredTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerEnteredTriggerBehavior::~PointerEnteredTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerEnteredTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerEntered({ this, &PointerEnteredTriggerBehavior::OnEvent });
	}

	void PointerEnteredTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerEntered(_eventToken);
		_eventToken = {};
	}
}
