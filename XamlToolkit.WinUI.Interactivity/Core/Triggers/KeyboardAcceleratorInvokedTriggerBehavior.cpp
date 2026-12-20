#include "pch.h"
#include "winrt_module_imports.h"
#include "KeyboardAcceleratorInvokedTriggerBehavior.h"
#if __has_include("KeyboardAcceleratorInvokedTriggerBehavior.g.cpp")
#include "KeyboardAcceleratorInvokedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	KeyboardAcceleratorInvokedTriggerBehavior::KeyboardAcceleratorInvokedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	KeyboardAcceleratorInvokedTriggerBehavior::~KeyboardAcceleratorInvokedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void KeyboardAcceleratorInvokedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator const& source)
	{
		_eventToken = source.Invoked({ this, &KeyboardAcceleratorInvokedTriggerBehavior::OnEvent });
	}

	void KeyboardAcceleratorInvokedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator const& source)
	{
		source.Invoked(_eventToken);
		_eventToken = {};
	}
}
