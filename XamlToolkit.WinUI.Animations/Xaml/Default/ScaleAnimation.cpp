#include "pch.h"
#include "winrt_module_imports.h"
#include "ScaleAnimation.h"
#if __has_include("ScaleAnimation.g.cpp")
#include "ScaleAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ScaleAnimation::ScaleAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ScaleAnimation::~ScaleAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
