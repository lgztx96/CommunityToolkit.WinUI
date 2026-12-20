#include "pch.h"
#include "winrt_module_imports.h"
#include "SurfaceDialOptions.h"
#if __has_include("SurfaceDialOptions.g.cpp")
#include "SurfaceDialOptions.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	SurfaceDialOptions::SurfaceDialOptions()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SurfaceDialOptions::~SurfaceDialOptions()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::XamlToolkit::WinUI::SurfaceDialOptions SurfaceDialOptions::Default()
	{
		static auto instance = winrt::make<implementation::SurfaceDialOptions>();
		return instance;
	}
}
