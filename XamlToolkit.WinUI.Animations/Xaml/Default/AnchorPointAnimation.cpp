#include "pch.h"
#include "winrt_module_imports.h"
#include "AnchorPointAnimation.h"
#if __has_include("AnchorPointAnimation.g.cpp")
#include "AnchorPointAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	AnchorPointAnimation::AnchorPointAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	AnchorPointAnimation::~AnchorPointAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
