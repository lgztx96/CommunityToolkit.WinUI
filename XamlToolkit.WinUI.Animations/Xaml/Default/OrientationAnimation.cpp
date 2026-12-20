#include "pch.h"
#include "winrt_module_imports.h"
#include "OrientationAnimation.h"
#if __has_include("OrientationAnimation.g.cpp")
#include "OrientationAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	OrientationAnimation::OrientationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	OrientationAnimation::~OrientationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
