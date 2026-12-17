#include "pch.h"
#include "winrt_module_imports.h"
#include "SuggestionRequestedEventArgs.h"
#if __has_include("SuggestionRequestedEventArgs.g.cpp")
#include "SuggestionRequestedEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	SuggestionRequestedEventArgs::SuggestionRequestedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SuggestionRequestedEventArgs::~SuggestionRequestedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
