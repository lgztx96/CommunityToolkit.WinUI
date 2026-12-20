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
		_eventToken = source.Invoked({ this, &KeyboardAcceleratorInvokedTriggerBehavior::OnInvoked });
	}

	void KeyboardAcceleratorInvokedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator const& source)
	{
		source.Invoked(_eventToken);
		_eventToken = {};
	}

	void KeyboardAcceleratorInvokedTriggerBehavior::OnInvoked(
		winrt::Windows::Foundation::IInspectable const& sender,
		winrt::Microsoft::UI::Xaml::Input::KeyboardAcceleratorInvokedEventArgs const& args)
	{
		// An unhandled accelerator also continues to the global accelerator table, which raises Invoked a second time for one key press
		// (see https://stackoverflow.com/questions/70350477/menuflyoutitem-keyboardaccelerators-fires-invoked-event-twice).
		args.Handled(true);
		OnEvent(sender, args);
	}
}
