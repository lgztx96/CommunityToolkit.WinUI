#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ColorKeyFrame.h"
#if __has_include("ColorKeyFrame.g.cpp")
#include "ColorKeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ColorKeyFrame::ColorKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorKeyFrame::~ColorKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty ColorKeyFrame::ValueProperty{ nullptr };
}
