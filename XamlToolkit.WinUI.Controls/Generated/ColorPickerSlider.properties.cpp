#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorPicker/ColorPickerSlider.h"

namespace winrt::XamlToolkit::WinUI::Controls::Primitives::implementation
{
	void ColorPickerSlider::EnsureProperties()
	{
		if (!ColorProperty)
		{
			ColorProperty = winrt::DependencyProperty::Register(
				L"Color",
				winrt::xaml_typename<winrt::Windows::UI::Color>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::Microsoft::UI::Colors::White()), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!ColorChannelProperty)
		{
			ColorChannelProperty = winrt::DependencyProperty::Register(
				L"ColorChannel",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::ColorChannel>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ColorChannel::Channel1), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!ColorRepresentationProperty)
		{
			ColorRepresentationProperty = winrt::DependencyProperty::Register(
				L"ColorRepresentation",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::ColorRepresentation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ColorRepresentation::Rgba), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!DefaultForegroundProperty)
		{
			DefaultForegroundProperty = winrt::DependencyProperty::Register(
				L"DefaultForeground",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!HsvColorProperty)
		{
			HsvColorProperty = winrt::DependencyProperty::Register(
				L"HsvColor",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::HsvColor>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::Helpers::ColorHelper::ToHsv(winrt::Microsoft::UI::Colors::White())), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!IsAlphaMaxForcedProperty)
		{
			IsAlphaMaxForcedProperty = winrt::DependencyProperty::Register(
				L"IsAlphaMaxForced",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!IsAutoUpdatingEnabledProperty)
		{
			IsAutoUpdatingEnabledProperty = winrt::DependencyProperty::Register(
				L"IsAutoUpdatingEnabled",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
		if (!IsSaturationValueMaxForcedProperty)
		{
			IsSaturationValueMaxForcedProperty = winrt::DependencyProperty::Register(
				L"IsSaturationValueMaxForced",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ColorPickerSlider::OnDependencyPropertyChanged));
		}
	}
}
