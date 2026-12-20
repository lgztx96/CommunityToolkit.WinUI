// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "SolidColorSourceExtension.g.h"
#include <xtk/ReferenceTracker.h>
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
	/// An effect that renders a standard 8bit SDR color on the available surface
	/// </summary>
	struct SolidColorSourceExtension : ReferenceTracker<SolidColorSourceExtension, SolidColorSourceExtensionT>
	{
		SolidColorSourceExtension();

		~SolidColorSourceExtension();

		/// <summary>
		/// Gets or sets the color to display
		/// </summary>
		wil::single_threaded_rw_property<winrt::Windows::UI::Color> Color;

		/// <inheritdoc/>
		winrt::Windows::Foundation::IInspectable ProvideValue() const
		{
			return Pipelines::PipelineBuilder::FromColor(Color());
		}

		winrt::Windows::Foundation::IInspectable ProvideValue([[maybe_unused]] winrt::Microsoft::UI::Xaml::IXamlServiceProvider const& provider) const
		{
			return ProvideValue();
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct SolidColorSourceExtension : SolidColorSourceExtensionT<SolidColorSourceExtension, implementation::SolidColorSourceExtension>
	{
	};
}