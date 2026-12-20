#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorPicker/FluentColorPalette.h"
#include "../ColorPicker/ColorPicker.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ColorPicker::EnsureProperties()
	{
		if (!CustomPaletteColorsProperty)
		{
			CustomPaletteColorsProperty = winrt::DependencyProperty::Register(
				L"CustomPaletteColors",
				winrt::xaml_typename<winrt::IObservableVector<winrt::Color>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ColorPicker::OnDependencyPropertyChanged));
		}
		if (!CustomPaletteColumnCountProperty)
		{
			CustomPaletteColumnCountProperty = winrt::DependencyProperty::Register(
				L"CustomPaletteColumnCount",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(4), &ColorPicker::OnDependencyPropertyChanged));
		}
		if (!CustomPaletteProperty)
		{
			CustomPaletteProperty = winrt::DependencyProperty::Register(
				L"CustomPalette",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::IColorPalette>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::make<FluentColorPalette>(), &ColorPicker::OnDependencyPropertyChanged));
		}
		if (!IsColorPaletteVisibleProperty)
		{
			IsColorPaletteVisibleProperty = winrt::DependencyProperty::Register(
				L"IsColorPaletteVisible",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ColorPicker::OnDependencyPropertyChanged));
		}
		if (!ShowAccentColorsProperty)
		{
			ShowAccentColorsProperty = winrt::DependencyProperty::Register(
				L"ShowAccentColors",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &ColorPicker::OnDependencyPropertyChanged));
		}
	}
}
