#include "pch.h"
#include "winrt_module_imports.h"
#include "SizeAnimation.h"
#if __has_include("SizeAnimation.g.cpp")
#include "SizeAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	SizeAnimation::SizeAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SizeAnimation::~SizeAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
