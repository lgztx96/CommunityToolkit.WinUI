// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "PipelineBrush.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "Base/XamlCompositionEffectBrushBase.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation::Collections;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	/// <summary>
	/// A <see cref="Brush"/> that renders a customizable Composition/Win2D effects pipeline
	/// </summary>
	struct PipelineBrush : PipelineBrushT<PipelineBrush, XamlCompositionEffectBrushBase>
	{
		PipelineBrush();

		~PipelineBrush();

		static void EnsureProperties();

		wil::single_threaded_rw_property<Pipelines::PipelineBuilder> Source{ nullptr };

		winrt::IVector<IPipelineEffect> Effects() const;
		void Effects(winrt::IVector<IPipelineEffect> const& value);

		static GlobalDependencyProperty EffectsProperty;

		Pipelines::PipelineBuilder OnPipelineRequested() override;
		void OnCompositionBrushUpdated() override;
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct PipelineBrush : PipelineBrushT<PipelineBrush, implementation::PipelineBrush>
	{
		PipelineBrush()
		{
			::winrt::XamlToolkit::WinUI::Media::implementation::EnsureProperties();
		}
	};
}