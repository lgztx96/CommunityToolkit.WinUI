#include "pch.h"
#include "winrt_module_imports.h"
#include "QuaternionAnimation.h"
#if __has_include("QuaternionAnimation.g.cpp")
#include "QuaternionAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	QuaternionAnimation::QuaternionAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	QuaternionAnimation::~QuaternionAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
