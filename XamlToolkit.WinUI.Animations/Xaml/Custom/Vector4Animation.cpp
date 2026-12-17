#include "pch.h"
#include "winrt_module_imports.h"
#include "Vector4Animation.h"
#if __has_include("Vector4Animation.g.cpp")
#include "Vector4Animation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Vector4Animation::Vector4Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Vector4Animation::~Vector4Animation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
