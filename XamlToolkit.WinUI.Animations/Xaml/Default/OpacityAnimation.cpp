#include "pch.h"
#include "winrt_module_imports.h"
#include "OpacityAnimation.h"
#if __has_include("OpacityAnimation.g.cpp")
#include "OpacityAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	OpacityAnimation::OpacityAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	OpacityAnimation::~OpacityAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
