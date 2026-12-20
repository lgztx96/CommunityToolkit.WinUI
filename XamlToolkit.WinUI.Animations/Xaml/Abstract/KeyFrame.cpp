#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "KeyFrame.h"
#if __has_include("KeyFrame.g.cpp")
#include "KeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	KeyFrame::KeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	KeyFrame::~KeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty KeyFrame::KeyProperty{ nullptr };

	GlobalDependencyProperty KeyFrame::ExpressionProperty{ nullptr };

	GlobalDependencyProperty KeyFrame::EasingTypeProperty{ nullptr };

	GlobalDependencyProperty KeyFrame::EasingModeProperty{ nullptr };
}
