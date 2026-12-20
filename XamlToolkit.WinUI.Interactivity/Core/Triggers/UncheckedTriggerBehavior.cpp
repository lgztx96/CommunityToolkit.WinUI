#include "pch.h"
#include "winrt_module_imports.h"
#include "UncheckedTriggerBehavior.h"
#if __has_include("UncheckedTriggerBehavior.g.cpp")
#include "UncheckedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	UncheckedTriggerBehavior::UncheckedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	UncheckedTriggerBehavior::~UncheckedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void UncheckedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source)
	{
		_eventToken = source.Unchecked({ this, &UncheckedTriggerBehavior::OnEvent });
	}

	void UncheckedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source)
	{
		source.Unchecked(_eventToken);
		_eventToken = {};
	}
}
