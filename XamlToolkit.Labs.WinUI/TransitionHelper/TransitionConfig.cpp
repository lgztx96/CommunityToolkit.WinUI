#include "pch.h"
#include "winrt_module_imports.h"
#include "TransitionConfig.h"
#if __has_include("TransitionConfig.g.cpp")
#include "TransitionConfig.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	TransitionConfig::TransitionConfig()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TransitionConfig::~TransitionConfig()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}