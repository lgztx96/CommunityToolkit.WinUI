#include "pch.h"
#include "winrt_module_imports.h"
#include "RotationAnimation.h"
#if __has_include("RotationAnimation.g.cpp")
#include "RotationAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	RotationAnimation::RotationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RotationAnimation::~RotationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
