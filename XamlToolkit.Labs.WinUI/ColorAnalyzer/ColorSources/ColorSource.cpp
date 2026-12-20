#include "pch.h"
#include "winrt_module_imports.h"
#include "ColorSource.h"
#if __has_include("ColorSource.g.cpp")
#include "ColorSource.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	ColorSource::ColorSource()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorSource::~ColorSource()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}


}
