// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include "winrt_module_imports.h"
#include "PipelineVisualFactory.h"
#if __has_include("PipelineVisualFactory.g.cpp")
#include "PipelineVisualFactory.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	PipelineVisualFactory::PipelineVisualFactory()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PipelineVisualFactory::~PipelineVisualFactory()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> PipelineVisualFactory::EffectsProperty =
		winrt::DependencyProperty::Register(
			L"Effects",
			winrt::xaml_typename<winrt::IVector<IPipelineEffect>>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(nullptr));
}