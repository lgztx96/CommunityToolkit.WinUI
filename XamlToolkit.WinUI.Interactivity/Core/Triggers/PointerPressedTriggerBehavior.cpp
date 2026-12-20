#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerPressedTriggerBehavior.h"
#if __has_include("PointerPressedTriggerBehavior.g.cpp")
#include "PointerPressedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerPressedTriggerBehavior::PointerPressedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerPressedTriggerBehavior::~PointerPressedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerPressedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerPressed({ this, &PointerPressedTriggerBehavior::OnEvent });
	}

	void PointerPressedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerPressed(_eventToken);
		_eventToken = {};
	}
}
