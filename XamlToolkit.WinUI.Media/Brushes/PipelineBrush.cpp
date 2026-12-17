// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include "winrt_module_imports.h"
#include "PipelineBrush.h"
#if __has_include("PipelineBrush.g.cpp")
#include "PipelineBrush.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	PipelineBrush::PipelineBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PipelineBrush::~PipelineBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> PipelineBrush::EffectsProperty =
		winrt::DependencyProperty::Register(
			L"Effects",
			winrt::xaml_typename<winrt::IVector<IPipelineEffect>>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(nullptr));

	winrt::IVector<IPipelineEffect> PipelineBrush::Effects() const
	{
		auto effects = GetValue(EffectsProperty())
						   .try_as<winrt::IVector<IPipelineEffect>>();

		if (!effects)
		{
			effects = winrt::single_threaded_vector<IPipelineEffect>();
			SetValue(EffectsProperty(), effects);
		}
		return effects;
	}

	void PipelineBrush::Effects(winrt::IVector<IPipelineEffect> const& value)
	{
		SetValue(EffectsProperty(), value);
	}

	Pipelines::PipelineBuilder PipelineBrush::OnPipelineRequested()
	{
	    const auto source = Source();
		auto builder = source ? source : Pipelines::PipelineBuilder::FromBackdrop();

		for (const auto& effect : wil::batched_range(Effects()))
		{
			builder = effect.AppendToBuilder(builder);
		}

		return builder;
	}

	void PipelineBrush::OnCompositionBrushUpdated()
	{
		for (const auto& effect : wil::batched_range(Effects()))
		{
			effect.NotifyCompositionBrushInUse(CompositionBrush());
		}
	}
}