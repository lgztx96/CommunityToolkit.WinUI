#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/BackdropGammaTransferBrush.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void BackdropGammaTransferBrush::EnsureProperties()
	{
		if (!AlphaAmplitudeProperty)
		{
			AlphaAmplitudeProperty = winrt::DependencyProperty::Register(
				L"AlphaAmplitude",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"AlphaAmplitude") });
		}
		if (!AlphaDisableProperty)
		{
			AlphaDisableProperty = winrt::DependencyProperty::Register(
				L"AlphaDisable",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false), &BackdropGammaTransferBrush::OnBooleanPropertyChanged });
		}
		if (!AlphaExponentProperty)
		{
			AlphaExponentProperty = winrt::DependencyProperty::Register(
				L"AlphaExponent",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"AlphaExponent") });
		}
		if (!AlphaOffsetProperty)
		{
			AlphaOffsetProperty = winrt::DependencyProperty::Register(
				L"AlphaOffset",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), OnScalarPropertyChangedHelper(L"AlphaOffset") });
		}
		if (!RedAmplitudeProperty)
		{
			RedAmplitudeProperty = winrt::DependencyProperty::Register(
				L"RedAmplitude",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"RedAmplitude") });
		}
		if (!RedDisableProperty)
		{
			RedDisableProperty = winrt::DependencyProperty::Register(
				L"RedDisable",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false), &BackdropGammaTransferBrush::OnBooleanPropertyChanged });
		}
		if (!RedExponentProperty)
		{
			RedExponentProperty = winrt::DependencyProperty::Register(
				L"RedExponent",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"RedExponent") });
		}
		if (!RedOffsetProperty)
		{
			RedOffsetProperty = winrt::DependencyProperty::Register(
				L"RedOffset",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), OnScalarPropertyChangedHelper(L"RedOffset") });
		}
		if (!GreenAmplitudeProperty)
		{
			GreenAmplitudeProperty = winrt::DependencyProperty::Register(
				L"GreenAmplitude",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"GreenAmplitude") });
		}
		if (!GreenDisableProperty)
		{
			GreenDisableProperty = winrt::DependencyProperty::Register(
				L"GreenDisable",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false), &BackdropGammaTransferBrush::OnBooleanPropertyChanged });
		}
		if (!GreenExponentProperty)
		{
			GreenExponentProperty = winrt::DependencyProperty::Register(
				L"GreenExponent",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"GreenExponent") });
		}
		if (!GreenOffsetProperty)
		{
			GreenOffsetProperty = winrt::DependencyProperty::Register(
				L"GreenOffset",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), OnScalarPropertyChangedHelper(L"GreenOffset") });
		}
		if (!BlueAmplitudeProperty)
		{
			BlueAmplitudeProperty = winrt::DependencyProperty::Register(
				L"BlueAmplitude",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"BlueAmplitude") });
		}
		if (!BlueDisableProperty)
		{
			BlueDisableProperty = winrt::DependencyProperty::Register(
				L"BlueDisable",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false), &BackdropGammaTransferBrush::OnBooleanPropertyChanged });
		}
		if (!BlueExponentProperty)
		{
			BlueExponentProperty = winrt::DependencyProperty::Register(
				L"BlueExponent",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), OnScalarPropertyChangedHelper(L"BlueExponent") });
		}
		if (!BlueOffsetProperty)
		{
			BlueOffsetProperty = winrt::DependencyProperty::Register(
				L"BlueOffset",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), OnScalarPropertyChangedHelper(L"BlueOffset") });
		}
	}
}
