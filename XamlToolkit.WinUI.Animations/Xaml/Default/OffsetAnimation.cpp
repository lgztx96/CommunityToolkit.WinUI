#include "pch.h"
#include "winrt_module_imports.h"
#include "OffsetAnimation.h"
#if __has_include("OffsetAnimation.g.cpp")
#include "OffsetAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	OffsetAnimation::OffsetAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	OffsetAnimation::~OffsetAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
