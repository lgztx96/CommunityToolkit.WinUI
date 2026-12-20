// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include "winrt_module_imports.h"
#include "DoubleToVisibilityConverter.h"
#if __has_include("DoubleToVisibilityConverter.g.cpp")
#include "DoubleToVisibilityConverter.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	DoubleToVisibilityConverter::DoubleToVisibilityConverter()
	{
		TrueValue(winrt::box_value(winrt::Visibility::Visible));
		FalseValue(winrt::box_value(winrt::Visibility::Collapsed));
		NullValue(winrt::box_value(winrt::Visibility::Collapsed));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	DoubleToVisibilityConverter::~DoubleToVisibilityConverter()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}