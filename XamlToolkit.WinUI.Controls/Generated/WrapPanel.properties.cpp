#include "pch.h"
#include "winrt_module_imports.h"
#include "../WrapPanel/WrapPanel.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void WrapPanel::EnsureProperties()
	{
		if (!HorizontalSpacingProperty)
		{
			HorizontalSpacingProperty = winrt::DependencyProperty::Register(
				L"HorizontalSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &WrapPanel::LayoutPropertyChanged));
		}
		if (!VerticalSpacingProperty)
		{
			VerticalSpacingProperty = winrt::DependencyProperty::Register(
				L"VerticalSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &WrapPanel::LayoutPropertyChanged));
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::Orientation::Horizontal), &WrapPanel::LayoutPropertyChanged));
		}
		if (!PaddingProperty)
		{
			PaddingProperty = winrt::DependencyProperty::Register(
				L"Padding",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::Thickness{ 0, 0, 0, 0 }), &WrapPanel::LayoutPropertyChanged));
		}
		if (!StretchChildProperty)
		{
			StretchChildProperty = winrt::DependencyProperty::Register(
				L"StretchChild",
				winrt::xaml_typename<enum StretchChild>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(StretchChild::None), &WrapPanel::LayoutPropertyChanged));
		}
	}
}
