#include "pch.h"
#include "winrt_module_imports.h"
#include "UnloadedTriggerBehavior.h"
#if __has_include("UnloadedTriggerBehavior.g.cpp")
#include "UnloadedTriggerBehavior.g.cpp"
#endif
#include "../ElementLoadState.h"
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	UnloadedTriggerBehavior::UnloadedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	UnloadedTriggerBehavior::~UnloadedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void UnloadedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		_eventToken = source.Unloaded({ this, &UnloadedTriggerBehavior::OnUnloaded });
	}

	void UnloadedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		source.Unloaded(_eventToken);
		_eventToken = {};
	}

	void UnloadedTriggerBehavior::OnUnloaded(
		winrt::Windows::Foundation::IInspectable const& sender,
		winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
	{
		if (!ElementLoadState::IsConfirmedLoaded(sender.try_as<winrt::Microsoft::UI::Xaml::FrameworkElement>()))
		{
			OnEvent(sender, e);
		}
	}
}
