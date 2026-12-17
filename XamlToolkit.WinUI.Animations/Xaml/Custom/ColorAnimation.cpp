#include "pch.h"
#include "winrt_module_imports.h"
#include "ColorAnimation.h"
#if __has_include("ColorAnimation.g.cpp")
#include "ColorAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ColorAnimation::ColorAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorAnimation::~ColorAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
