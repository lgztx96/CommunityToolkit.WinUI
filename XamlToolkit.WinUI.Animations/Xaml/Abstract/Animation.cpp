#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "Animation.h"
#if __has_include("Animation.g.cpp")
#include "Animation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Animation::Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Animation::~Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty Animation::DelayProperty{ nullptr };

	GlobalDependencyProperty Animation::DurationProperty{ nullptr };

	GlobalDependencyProperty Animation::EasingTypeProperty{ nullptr };

	GlobalDependencyProperty Animation::EasingModeProperty{ nullptr };

	GlobalDependencyProperty Animation::RepeatProperty{ nullptr };

	GlobalDependencyProperty Animation::DelayBehaviorProperty{ nullptr };
}
