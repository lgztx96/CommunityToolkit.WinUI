#include "pch.h"
#include "winrt_module_imports.h"
#include "PreviewFailedEventArgs.h"
#if __has_include("PreviewFailedEventArgs.g.cpp")
#include "PreviewFailedEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	PreviewFailedEventArgs::PreviewFailedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PreviewFailedEventArgs::PreviewFailedEventArgs(winrt::hstring const& error) : Error(error)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PreviewFailedEventArgs::~PreviewFailedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
