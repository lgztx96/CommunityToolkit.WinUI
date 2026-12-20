#include "pch.h"
#include "winrt_module_imports.h"
#include "Vector3Animation.h"
#if __has_include("Vector3Animation.g.cpp")
#include "Vector3Animation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Vector3Animation::Vector3Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Vector3Animation::~Vector3Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
