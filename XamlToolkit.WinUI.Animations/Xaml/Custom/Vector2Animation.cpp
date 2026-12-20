#include "pch.h"
#include "winrt_module_imports.h"
#include "Vector2Animation.h"
#if __has_include("Vector2Animation.g.cpp")
#include "Vector2Animation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Vector2Animation::Vector2Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Vector2Animation::~Vector2Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
