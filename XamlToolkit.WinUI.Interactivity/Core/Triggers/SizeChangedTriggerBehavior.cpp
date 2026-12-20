#include "pch.h"
#include "winrt_module_imports.h"
#include "SizeChangedTriggerBehavior.h"
#if __has_include("SizeChangedTriggerBehavior.g.cpp")
#include "SizeChangedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	SizeChangedTriggerBehavior::SizeChangedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SizeChangedTriggerBehavior::~SizeChangedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void SizeChangedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		_eventToken = source.SizeChanged({ this, &SizeChangedTriggerBehavior::OnEvent });
	}

	void SizeChangedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source)
	{
		source.SizeChanged(_eventToken);
		_eventToken = {};
	}
}
