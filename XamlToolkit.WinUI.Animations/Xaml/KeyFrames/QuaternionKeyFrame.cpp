#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "QuaternionKeyFrame.h"
#if __has_include("QuaternionKeyFrame.g.cpp")
#include "QuaternionKeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	QuaternionKeyFrame::QuaternionKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	QuaternionKeyFrame::~QuaternionKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty QuaternionKeyFrame::ValueProperty{ nullptr };
}
