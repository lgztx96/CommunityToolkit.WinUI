#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorPicker/ColorPickerButton.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ColorPickerButton::EnsureProperties()
	{
		if (!ColorPickerStyleProperty)
		{
			ColorPickerStyleProperty = winrt::DependencyProperty::Register(
				L"ColorPickerStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!FlyoutPresenterStyleProperty)
		{
			FlyoutPresenterStyleProperty = winrt::DependencyProperty::Register(
				L"FlyoutPresenterStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!SelectedColorProperty)
		{
			SelectedColorProperty = winrt::DependencyProperty::Register(
				L"SelectedColor",
				winrt::xaml_typename<winrt::Color>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ColorPickerButton::SelectedColorChanged));
		}
	}
}
