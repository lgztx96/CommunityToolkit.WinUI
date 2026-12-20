#include "pch.h"
#include "winrt_module_imports.h"
#include "ScalarAnimation.h"
#if __has_include("ScalarAnimation.g.cpp")
#include "ScalarAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ScalarAnimation::ScalarAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ScalarAnimation::~ScalarAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
