#include "pch.h"
#include "winrt_module_imports.h"
#include "../RadialGauge/RadialGauge.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void RadialGauge::EnsureProperties()
	{
		if (!IsInteractiveProperty)
		{
			IsInteractiveProperty = winrt::DependencyProperty::Register(
				L"IsInteractive",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(true), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnInteractivityChanged) });
		}
		if (!ScaleWidthProperty)
		{
			ScaleWidthProperty = winrt::DependencyProperty::Register(
				L"ScaleWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(12.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnScaleChanged) });
		}
		if (!StepSizeProperty)
		{
			StepSizeProperty = winrt::DependencyProperty::Register(
				L"StepSize",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0) });
		}
		if (!NeedleBrushProperty)
		{
			NeedleBrushProperty = winrt::DependencyProperty::Register(
				L"NeedleBrush",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!NeedleBorderBrushProperty)
		{
			NeedleBorderBrushProperty = winrt::DependencyProperty::Register(
				L"NeedleBorderBrush",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!UnitProperty)
		{
			UnitProperty = winrt::DependencyProperty::Register(
				L"Unit",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L""), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnUnitChanged) });
		}
		if (!TrailBrushProperty)
		{
			TrailBrushProperty = winrt::DependencyProperty::Register(
				L"TrailBrush",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!ScaleBrushProperty)
		{
			ScaleBrushProperty = winrt::DependencyProperty::Register(
				L"ScaleBrush",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!ScaleTickBrushProperty)
		{
			ScaleTickBrushProperty = winrt::DependencyProperty::Register(
				L"ScaleTickBrush",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickBrushProperty)
		{
			TickBrushProperty = winrt::DependencyProperty::Register(
				L"TickBrush",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!ValueStringFormatProperty)
		{
			ValueStringFormatProperty = winrt::DependencyProperty::Register(
						L"ValueStringFormat",
						winrt::xaml_typename<winrt::hstring>(),
						winrt::xaml_typename<class_type>(),
						winrt::PropertyMetadata{ winrt::box_value(L"{:.0f}"), [](auto& s, auto&)
				{
					auto radialGauge = s.template try_as<class_type>();
				auto self = winrt::get_self<RadialGauge>(radialGauge);
				self->OnValueChanged(s);
			} });
		}
		if (!NeedleLengthProperty)
		{
			NeedleLengthProperty = winrt::DependencyProperty::Register(
				L"NeedleLength",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(58.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!NeedleBorderThicknessProperty)
		{
			NeedleBorderThicknessProperty = winrt::DependencyProperty::Register(
				L"NeedleBorderThickness",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!NeedleWidthProperty)
		{
			NeedleWidthProperty = winrt::DependencyProperty::Register(
				L"NeedleWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(5.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!ScalePaddingProperty)
		{
			ScalePaddingProperty = winrt::DependencyProperty::Register(
				L"ScalePadding",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!ScaleTickWidthProperty)
		{
			ScaleTickWidthProperty = winrt::DependencyProperty::Register(
				L"ScaleTickWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!ScaleTickLengthProperty)
		{
			ScaleTickLengthProperty = winrt::DependencyProperty::Register(
				L"ScaleTickLength",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(12.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!ScaleTickCornerRadiusProperty)
		{
			ScaleTickCornerRadiusProperty = winrt::DependencyProperty::Register(
				L"ScaleTickCornerRadius",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(2.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickSpacingProperty)
		{
			TickSpacingProperty = winrt::DependencyProperty::Register(
				L"TickSpacing",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(15), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickWidthProperty)
		{
			TickWidthProperty = winrt::DependencyProperty::Register(
				L"TickWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(2.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickLengthProperty)
		{
			TickLengthProperty = winrt::DependencyProperty::Register(
				L"TickLength",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(6.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickPaddingProperty)
		{
			TickPaddingProperty = winrt::DependencyProperty::Register(
				L"TickPadding",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(24.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!TickCornerRadiusProperty)
		{
			TickCornerRadiusProperty = winrt::DependencyProperty::Register(
				L"TickCornerRadius",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(2.0), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnFaceChanged) });
		}
		if (!MinAngleProperty)
		{
			MinAngleProperty = winrt::DependencyProperty::Register(
				L"MinAngle",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(-150), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnScaleChanged) });
		}
		if (!MaxAngleProperty)
		{
			MaxAngleProperty = winrt::DependencyProperty::Register(
				L"MaxAngle",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(150), static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(RadialGauge::OnScaleChanged) });
		}
		if (!ValueAngleProperty)
		{
			ValueAngleProperty = winrt::DependencyProperty::Register(
				L"ValueAngle",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
