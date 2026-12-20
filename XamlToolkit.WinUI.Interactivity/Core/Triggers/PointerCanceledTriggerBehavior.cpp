#include "pch.h"
#include "winrt_module_imports.h"
#include "PointerCanceledTriggerBehavior.h"
#if __has_include("PointerCanceledTriggerBehavior.g.cpp")
#include "PointerCanceledTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	PointerCanceledTriggerBehavior::PointerCanceledTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PointerCanceledTriggerBehavior::~PointerCanceledTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void PointerCanceledTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		_eventToken = source.PointerCanceled({ this, &PointerCanceledTriggerBehavior::OnEvent });
	}

	void PointerCanceledTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source)
	{
		source.PointerCanceled(_eventToken);
		_eventToken = {};
	}
}
