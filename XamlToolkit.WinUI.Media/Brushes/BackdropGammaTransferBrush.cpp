// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "BackdropGammaTransferBrush.h"
#if __has_include("BackdropGammaTransferBrush.g.cpp")
#include "BackdropGammaTransferBrush.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	BackdropGammaTransferBrush::BackdropGammaTransferBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BackdropGammaTransferBrush::~BackdropGammaTransferBrush()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	// Alpha channel properties
	GlobalDependencyProperty BackdropGammaTransferBrush::AlphaAmplitudeProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::AlphaDisableProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::AlphaExponentProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::AlphaOffsetProperty{ nullptr };

	// Red channel properties
	GlobalDependencyProperty BackdropGammaTransferBrush::RedAmplitudeProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::RedDisableProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::RedExponentProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::RedOffsetProperty{ nullptr };

	// Green channel properties
	GlobalDependencyProperty BackdropGammaTransferBrush::GreenAmplitudeProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::GreenDisableProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::GreenExponentProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::GreenOffsetProperty{ nullptr };

	// Blue channel properties
	GlobalDependencyProperty BackdropGammaTransferBrush::BlueAmplitudeProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::BlueDisableProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::BlueExponentProperty{ nullptr };

	GlobalDependencyProperty BackdropGammaTransferBrush::BlueOffsetProperty{ nullptr };

	// Alpha channel setters
	double BackdropGammaTransferBrush::AlphaAmplitude() const
	{
		return winrt::unbox_value<double>(GetValue(AlphaAmplitudeProperty()));
	}
	void BackdropGammaTransferBrush::AlphaAmplitude(double value)
	{
		SetValue(AlphaAmplitudeProperty(), winrt::box_value(value));
	}

	bool BackdropGammaTransferBrush::AlphaDisable() const
	{
		return winrt::unbox_value<bool>(GetValue(AlphaDisableProperty()));
	}
	void BackdropGammaTransferBrush::AlphaDisable(bool value)
	{
		SetValue(AlphaDisableProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::AlphaExponent() const
	{
		return winrt::unbox_value<double>(GetValue(AlphaExponentProperty()));
	}
	void BackdropGammaTransferBrush::AlphaExponent(double value)
	{
		SetValue(AlphaExponentProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::AlphaOffset() const
	{
		return winrt::unbox_value<double>(GetValue(AlphaOffsetProperty()));
	}
	void BackdropGammaTransferBrush::AlphaOffset(double value)
	{
		SetValue(AlphaOffsetProperty(), winrt::box_value(value));
	}

	// Red channel setters
	double BackdropGammaTransferBrush::RedAmplitude() const
	{
		return winrt::unbox_value<double>(GetValue(RedAmplitudeProperty()));
	}
	void BackdropGammaTransferBrush::RedAmplitude(double value)
	{
		SetValue(RedAmplitudeProperty(), winrt::box_value(value));
	}

	bool BackdropGammaTransferBrush::RedDisable() const
	{
		return winrt::unbox_value<bool>(GetValue(RedDisableProperty()));
	}
	void BackdropGammaTransferBrush::RedDisable(bool value)
	{
		SetValue(RedDisableProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::RedExponent() const
	{
		return winrt::unbox_value<double>(GetValue(RedExponentProperty()));
	}
	void BackdropGammaTransferBrush::RedExponent(double value)
	{
		SetValue(RedExponentProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::RedOffset() const
	{
		return winrt::unbox_value<double>(GetValue(RedOffsetProperty()));
	}
	void BackdropGammaTransferBrush::RedOffset(double value)
	{
		SetValue(RedOffsetProperty(), winrt::box_value(value));
	}

	// Green channel setters
	double BackdropGammaTransferBrush::GreenAmplitude() const
	{
		return winrt::unbox_value<double>(GetValue(GreenAmplitudeProperty()));
	}
	void BackdropGammaTransferBrush::GreenAmplitude(double value)
	{
		SetValue(GreenAmplitudeProperty(), winrt::box_value(value));
	}

	bool BackdropGammaTransferBrush::GreenDisable() const
	{
		return winrt::unbox_value<bool>(GetValue(GreenDisableProperty()));
	}
	void BackdropGammaTransferBrush::GreenDisable(bool value)
	{
		SetValue(GreenDisableProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::GreenExponent() const
	{
		return winrt::unbox_value<double>(GetValue(GreenExponentProperty()));
	}
	void BackdropGammaTransferBrush::GreenExponent(double value)
	{
		SetValue(GreenExponentProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::GreenOffset() const
	{
		return winrt::unbox_value<double>(GetValue(GreenOffsetProperty()));
	}
	void BackdropGammaTransferBrush::GreenOffset(double value)
	{
		SetValue(GreenOffsetProperty(), winrt::box_value(value));
	}

	// Blue channel setters
	double BackdropGammaTransferBrush::BlueAmplitude() const
	{
		return winrt::unbox_value<double>(GetValue(BlueAmplitudeProperty()));
	}
	void BackdropGammaTransferBrush::BlueAmplitude(double value)
	{
		SetValue(BlueAmplitudeProperty(), winrt::box_value(value));
	}

	bool BackdropGammaTransferBrush::BlueDisable() const
	{
		return winrt::unbox_value<bool>(GetValue(BlueDisableProperty()));
	}
	void BackdropGammaTransferBrush::BlueDisable(bool value)
	{
		SetValue(BlueDisableProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::BlueExponent() const
	{
		return winrt::unbox_value<double>(GetValue(BlueExponentProperty()));
	}
	void BackdropGammaTransferBrush::BlueExponent(double value)
	{
		SetValue(BlueExponentProperty(), winrt::box_value(value));
	}

	double BackdropGammaTransferBrush::BlueOffset() const
	{
		return winrt::unbox_value<double>(GetValue(BlueOffsetProperty()));
	}
	void BackdropGammaTransferBrush::BlueOffset(double value)
	{
		SetValue(BlueOffsetProperty(), winrt::box_value(value));
	}

	winrt::PropertyChangedCallback BackdropGammaTransferBrush::OnScalarPropertyChangedHelper(std::wstring_view propertyName)
	{
		return [&](auto&& d, auto&& e)
		{
			auto brush = d.template as<winrt::XamlToolkit::WinUI::Media::BackdropGammaTransferBrush>();
			auto self = winrt::get_self<BackdropGammaTransferBrush>(brush);

			if (auto compositionBrush = self->CompositionBrush())
			{
				compositionBrush.Properties().InsertScalar(winrt::format(L"GammaTransfer.{}", propertyName), static_cast<float>(winrt::unbox_value<double>(e.NewValue())));
			}
		};
	}

	void BackdropGammaTransferBrush::OnBooleanPropertyChanged(
		winrt::DependencyObject const& d,
		[[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		auto brush = d.as<winrt::XamlToolkit::WinUI::Media::BackdropGammaTransferBrush>();
		auto self = winrt::get_self<BackdropGammaTransferBrush>(brush);
		self->OnDisconnected();
		self->OnConnected();
	}

	winrt::fire_and_forget BackdropGammaTransferBrush::OnConnected()
	{
		// Delay creating composition resources until they're required.
		if (CompositionBrush() == nullptr)
		{
			winrt::Microsoft::UI::Composition::CompositionCapabilities compositionCapabilities;

			// Abort if effects aren't supported.
			if (!compositionCapabilities.AreEffectsSupported())
			{
				co_return;
			}

			auto compositor = winrt::CompositionTarget::GetCompositorForCurrentThread();

			auto backdrop = compositor.CreateBackdropBrush();

			// Use a Win2D blur affect applied to a CompositionBackdropBrush.
			auto graphicsEffect = winrt::Microsoft::Graphics::Canvas::Effects::GammaTransferEffect();
			graphicsEffect.Name(L"GammaTransfer");
			graphicsEffect.AlphaAmplitude(static_cast<float>(AlphaAmplitude()));
			graphicsEffect.AlphaDisable(AlphaDisable());
			graphicsEffect.AlphaExponent(static_cast<float>(AlphaExponent()));
			graphicsEffect.AlphaOffset(static_cast<float>(AlphaOffset()));
			graphicsEffect.RedAmplitude(static_cast<float>(RedAmplitude()));
			graphicsEffect.RedDisable(RedDisable());
			graphicsEffect.RedExponent(static_cast<float>(RedExponent()));
			graphicsEffect.RedOffset(static_cast<float>(RedOffset()));
			graphicsEffect.GreenAmplitude(static_cast<float>(GreenAmplitude()));
			graphicsEffect.GreenDisable(GreenDisable());
			graphicsEffect.GreenExponent(static_cast<float>(GreenExponent()));
			graphicsEffect.GreenOffset(static_cast<float>(GreenOffset()));
			graphicsEffect.BlueAmplitude(static_cast<float>(BlueAmplitude()));
			graphicsEffect.BlueDisable(BlueDisable());
			graphicsEffect.BlueExponent(static_cast<float>(BlueExponent()));
			graphicsEffect.BlueOffset(static_cast<float>(BlueOffset()));

			// Source
			graphicsEffect.Source(winrt::Microsoft::UI::Composition::CompositionEffectSourceParameter(L"backdrop"));

			std::vector<winrt::hstring> animatableProperties = {
				L"GammaTransfer.AlphaAmplitude",
				L"GammaTransfer.AlphaExponent",
				L"GammaTransfer.AlphaOffset",
				L"GammaTransfer.RedAmplitude",
				L"GammaTransfer.RedExponent",
				L"GammaTransfer.RedOffset",
				L"GammaTransfer.GreenAmplitude",
				L"GammaTransfer.GreenExponent",
				L"GammaTransfer.GreenOffset",
				L"GammaTransfer.BlueAmplitude",
				L"GammaTransfer.BlueExponent",
				L"GammaTransfer.BlueOffset",
			};
			auto effectFactory = compositor.CreateEffectFactory(graphicsEffect, animatableProperties);
			auto effectBrush = effectFactory.CreateBrush();

			effectBrush.SetSourceParameter(L"backdrop", backdrop);

			CompositionBrush(effectBrush);
		}
	}

	void BackdropGammaTransferBrush::OnDisconnected()
	{
		// Dispose of composition resources when no longer in use.
		if (auto brush = CompositionBrush())
		{
			brush.Close();
			CompositionBrush(nullptr);
		}
	}
}