// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "TileSourceExtension.g.h"
#include "../Abstract/ImageSourceBaseExtension.h"
#include "../Pipelines/PipelineBuilder.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	/// <summary>
	/// An effect that loads an image and replicates it to cover all the available surface area
	/// </summary>
	/// <remarks>This effect maps to the Win2D BorderEffect effect</remarks>
	struct TileSourceExtension : TileSourceExtensionT<TileSourceExtension, ImageSourceBaseExtension>
	{
		TileSourceExtension();

		~TileSourceExtension();

		winrt::Windows::Foundation::IInspectable ProvideValue() override
		{
			const auto& uri = Uri();
			if (!uri)
			{
				throw winrt::hresult_invalid_argument(L"Uri cannot be null");
			}
			return Pipelines::PipelineBuilder::FromTiles(uri, DpiMode(), CacheMode());
		}

		winrt::Windows::Foundation::IInspectable ProvideValue([[maybe_unused]] winrt::Microsoft::UI::Xaml::IXamlServiceProvider const& provider) override
		{
			return ProvideValue();
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct TileSourceExtension : TileSourceExtensionT<TileSourceExtension, implementation::TileSourceExtension>
	{
	};
}
