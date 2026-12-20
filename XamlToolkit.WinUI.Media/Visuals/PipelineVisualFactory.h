// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "PipelineVisualFactory.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "PipelineVisualFactoryBase.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#else
import winrt.XamlToolkit.WinUI.Media.Pipelines;
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Composition;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	/// <summary>
	/// A builder type for <see cref="SpriteVisual"/> instance to apply to UI elements.
	/// </summary>
	struct PipelineVisualFactory : PipelineVisualFactoryT<PipelineVisualFactory, PipelineVisualFactoryBase>
	{
		PipelineVisualFactory();

		~PipelineVisualFactory();

		static void EnsureProperties();

		/// <summary>
		/// Gets or sets the source for the current pipeline.
		/// </summary>
		wil::single_threaded_rw_property<Pipelines::PipelineBuilder> Source{ nullptr };

		/// <summary>
		/// Gets or sets the collection of effects to use in the current pipeline.
		/// </summary>
		winrt::IVector<IPipelineEffect> Effects() const
		{
			auto effects = GetValue(EffectsProperty()).try_as<winrt::IVector<IPipelineEffect>>();
			if (!effects)
			{
				effects = winrt::single_threaded_vector<IPipelineEffect>();
				SetValue(EffectsProperty(), effects);
			}

			return effects;
		}

		void Effects(winrt::IVector<IPipelineEffect> const& value)
		{
			SetValue(EffectsProperty(), value);
		}

		static GlobalDependencyProperty EffectsProperty;

		/// <summary>
		/// Creates a <see cref="Visual"/> to attach to the target element.
		/// </summary>
		winrt::IAsyncOperation<winrt::Visual> GetAttachedVisualAsync(winrt::UIElement const& element) override
		{
			auto strongThis = get_strong();

			auto visual = co_await PipelineVisualFactoryBase::GetAttachedVisualAsync(element);

			auto spriteVisual = visual.as<winrt::SpriteVisual>();

			for (const auto& effect : wil::batched_range(Effects()))
			{
				effect.NotifyCompositionBrushInUse(spriteVisual.Brush());
			}

			co_return visual;
		}

		/// <summary>
		/// A method that builds and returns the <see cref="PipelineBuilder"/> pipeline to use in the current instance.
		/// </summary>
		Pipelines::PipelineBuilder OnPipelineRequested() override
		{
			auto builder = Source() ? Source() : Pipelines::PipelineBuilder::FromBackdrop();

			for (const auto& effect : wil::batched_range(Effects()))
			{
				builder = effect.AppendToBuilder(builder);
			}

			return builder;
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct PipelineVisualFactory : PipelineVisualFactoryT<PipelineVisualFactory, implementation::PipelineVisualFactory>
	{
		PipelineVisualFactory()
		{
			::winrt::XamlToolkit::WinUI::Media::implementation::EnsureProperties();
		}
	};
}