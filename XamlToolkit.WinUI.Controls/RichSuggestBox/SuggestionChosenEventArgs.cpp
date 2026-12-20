#include "pch.h"
#include "winrt_module_imports.h"
#include "SuggestionChosenEventArgs.h"
#if __has_include("SuggestionChosenEventArgs.g.cpp")
#include "SuggestionChosenEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	SuggestionChosenEventArgs::SuggestionChosenEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SuggestionChosenEventArgs::~SuggestionChosenEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
