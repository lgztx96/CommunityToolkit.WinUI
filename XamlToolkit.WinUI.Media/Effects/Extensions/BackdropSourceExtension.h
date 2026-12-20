// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "BackdropSourceExtension.g.h"
#include <xtk/ReferenceTracker.h>
#include "../Pipelines/PipelineBuilder.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/XamlToolkit.WinUI.Media.Pipelines.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#else
import winrt.XamlToolkit.WinUI.Media.Pipelines;
#endif

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	/// <summary>
	/// A backdrop effect that can sample from a specified source
	/// </summary>
	struct BackdropSourceExtension : ReferenceTracker<BackdropSourceExtension, BackdropSourceExtensionT>
	{
		BackdropSourceExtension();

		~BackdropSourceExtension();

		winrt::Windows::Foundation::IInspectable ProvideValue() const
		{
			return Pipelines::PipelineBuilder::FromBackdrop();
		}

		winrt::Windows::Foundation::IInspectable ProvideValue([[maybe_unused]] winrt::Microsoft::UI::Xaml::IXamlServiceProvider const& provider) const
		{
			return ProvideValue();
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct BackdropSourceExtension : BackdropSourceExtensionT<BackdropSourceExtension, implementation::BackdropSourceExtension>
	{
	};
}