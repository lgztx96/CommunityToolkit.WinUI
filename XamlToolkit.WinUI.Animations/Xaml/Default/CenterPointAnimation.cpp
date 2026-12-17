#include "pch.h"
#include "winrt_module_imports.h"
#include "CenterPointAnimation.h"
#if __has_include("CenterPointAnimation.g.cpp")
#include "CenterPointAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	CenterPointAnimation::CenterPointAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	CenterPointAnimation::~CenterPointAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
