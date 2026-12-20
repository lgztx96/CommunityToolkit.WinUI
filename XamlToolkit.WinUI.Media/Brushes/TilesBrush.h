// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "TilesBrush.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "Base/XamlCompositionEffectBrushBase.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.Foundation.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	/// <summary>
	/// A <see cref="XamlCompositionBrush"/> that displays a tiled image
	/// </summary>
	struct TilesBrush : TilesBrushT<TilesBrush, XamlCompositionEffectBrushBase>
	{
		TilesBrush();

		~TilesBrush();

		static void EnsureProperties();

		winrt::Uri TextureUri() const;
		void TextureUri(winrt::Uri const& value);

		static GlobalDependencyProperty TextureUriProperty;

		DpiMode DpiMode() const;
		void DpiMode(Media::DpiMode value);

		static GlobalDependencyProperty DpiModeProperty;

		Pipelines::PipelineBuilder OnPipelineRequested() override;

	private:
		static void OnDependencyPropertyChanged(
			winrt::DependencyObject const& d,
			winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct TilesBrush : TilesBrushT<TilesBrush, implementation::TilesBrush>
	{
		TilesBrush()
		{
			::winrt::XamlToolkit::WinUI::Media::implementation::EnsureProperties();
		}
	};
}