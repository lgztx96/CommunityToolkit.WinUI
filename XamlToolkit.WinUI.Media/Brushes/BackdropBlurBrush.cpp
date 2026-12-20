// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "BackdropBlurBrush.h"
#if __has_include("BackdropBlurBrush.g.cpp")
#include "BackdropBlurBrush.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	BackdropBlurBrush::BackdropBlurBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BackdropBlurBrush::~BackdropBlurBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty BackdropBlurBrush::AmountProperty{ nullptr };

	double BackdropBlurBrush::Amount() const
	{
		return winrt::unbox_value<double>(GetValue(AmountProperty()));
	}

	void BackdropBlurBrush::Amount(double value)
	{
		SetValue(AmountProperty(), winrt::box_value(value));
	}

	void BackdropBlurBrush::OnAmountChanged(
		winrt::DependencyObject const& d,
		[[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		auto brush = d.as<winrt::XamlToolkit::WinUI::Media::BackdropBlurBrush>();
		auto self = winrt::get_self<BackdropBlurBrush>(brush);
		if (auto target = self->CompositionBrush())
		{
			if (self->_amountSetter)
			{
				self->_amountSetter(target, static_cast<float>(self->Amount()));
			}
		}
	}

	Pipelines::PipelineBuilder BackdropBlurBrush::OnPipelineRequested()
	{
		return winrt::make<Pipelines::implementation::PipelineBuilder>(
			Pipelines::PipelineBuilderImpl::FromBackdrop()
				.Blur(static_cast<float>(Amount()), _amountSetter));
	}
}