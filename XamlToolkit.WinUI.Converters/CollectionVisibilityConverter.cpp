// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include "winrt_module_imports.h"
#include "CollectionVisibilityConverter.h"
#if __has_include("CollectionVisibilityConverter.g.cpp")
#include "CollectionVisibilityConverter.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	CollectionVisibilityConverter::CollectionVisibilityConverter()
	{
		NotEmptyValue(winrt::box_value(winrt::Visibility::Visible));
		EmptyValue(winrt::box_value(winrt::Visibility::Collapsed));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	CollectionVisibilityConverter::~CollectionVisibilityConverter()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}