#include "pch.h"
#include "winrt_module_imports.h"
#include "LoadedTriggerBehavior.h"
#if __has_include("LoadedTriggerBehavior.g.cpp")
#include "LoadedTriggerBehavior.g.cpp"
#endif
#include "../ElementLoadState.h"
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	LoadedTriggerBehavior::LoadedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	LoadedTriggerBehavior::~LoadedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void LoadedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		// The event is subscribed to before the state of the element is checked, so that the order of the two never matters: an element that
		// is not loaded yet always gets the event, and one that already is gets the immediate call below. A handler added while the event is
		// being raised doesn't get that raise, so there are no duplicates.
		_eventToken = source.Loaded({ this, &LoadedTriggerBehavior::OnEvent });

		if (ElementLoadState::HasRaisedLoaded(source))
		{
			try
			{
				OnEvent(source, nullptr);
			}
			catch (...)
			{
				// If RegisterEvent throws, UnregisterEvent is not called, so the subscription can't be left behind
				source.Loaded(_eventToken);
				_eventToken = {};
				throw;
			}
		}
	}

	void LoadedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		source.Loaded(_eventToken);
		_eventToken = {};
	}
}
