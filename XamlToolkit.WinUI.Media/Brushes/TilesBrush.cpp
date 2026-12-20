// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TilesBrush.h"
#if __has_include("TilesBrush.g.cpp")
#include "TilesBrush.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	TilesBrush::TilesBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TilesBrush::~TilesBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty TilesBrush::TextureUriProperty{ nullptr };

	GlobalDependencyProperty TilesBrush::DpiModeProperty{ nullptr };

	winrt::Uri TilesBrush::TextureUri() const
	{
		return GetValue(TextureUriProperty()).try_as<winrt::Uri>();
	}

	void TilesBrush::TextureUri(winrt::Uri const& value)
	{
		SetValue(TextureUriProperty(), value);
	}

	DpiMode TilesBrush::DpiMode() const
	{
		return winrt::unbox_value<Media::DpiMode>(GetValue(DpiModeProperty()));
	}

	void TilesBrush::DpiMode(Media::DpiMode value)
	{
		SetValue(DpiModeProperty(), winrt::box_value(value));
	}

	void TilesBrush::OnDependencyPropertyChanged(
		winrt::DependencyObject const& d,
		[[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		auto brush = d.as<winrt::XamlToolkit::WinUI::Media::TilesBrush>();
		auto self = winrt::get_self<TilesBrush>(brush);
		if (self->CompositionBrush())
		{
			self->XamlCompositionEffectBrushBase::OnDisconnected();
			self->XamlCompositionEffectBrushBase::OnConnected();
		}
	}

	Pipelines::PipelineBuilder TilesBrush::OnPipelineRequested()
	{
		if (auto uri = TextureUri())
		{
			return Pipelines::PipelineBuilder::FromTiles(uri, DpiMode(), Media::CacheMode::Default);
		}
		return Pipelines::PipelineBuilder::FromColor({});
	}
}