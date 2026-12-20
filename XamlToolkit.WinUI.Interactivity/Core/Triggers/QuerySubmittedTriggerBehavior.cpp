#include "pch.h"
#include "winrt_module_imports.h"
#include "QuerySubmittedTriggerBehavior.h"
#if __has_include("QuerySubmittedTriggerBehavior.g.cpp")
#include "QuerySubmittedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	QuerySubmittedTriggerBehavior::QuerySubmittedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	QuerySubmittedTriggerBehavior::~QuerySubmittedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void QuerySubmittedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source)
	{
		_eventToken = source.QuerySubmitted({ this, &QuerySubmittedTriggerBehavior::OnEvent });
	}

	void QuerySubmittedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source)
	{
		source.QuerySubmitted(_eventToken);
		_eventToken = {};
	}
}
