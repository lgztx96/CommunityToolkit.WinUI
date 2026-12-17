#include "pch.h"
#include "winrt_module_imports.h"
#include "RotationInDegreesAnimation.h"
#if __has_include("RotationInDegreesAnimation.g.cpp")
#include "RotationInDegreesAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	RotationInDegreesAnimation::RotationInDegreesAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RotationInDegreesAnimation::~RotationInDegreesAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
