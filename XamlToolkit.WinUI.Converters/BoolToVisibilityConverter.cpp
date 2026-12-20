#include "pch.h"
#include "winrt_module_imports.h"
#include "BoolToVisibilityConverter.h"
#if __has_include("BoolToVisibilityConverter.g.cpp")
#include "BoolToVisibilityConverter.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	BoolToVisibilityConverter::BoolToVisibilityConverter()
	{
		TrueValue(winrt::box_value(winrt::Visibility::Visible));
		FalseValue(winrt::box_value(winrt::Visibility::Collapsed));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BoolToVisibilityConverter::~BoolToVisibilityConverter()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
