#include "pch.h"
#include "winrt_module_imports.h"
#include "RotationAxisAnimation.h"
#if __has_include("RotationAxisAnimation.g.cpp")
#include "RotationAxisAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	RotationAxisAnimation::RotationAxisAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RotationAxisAnimation::~RotationAxisAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
