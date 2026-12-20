#include "pch.h"
#include "winrt_module_imports.h"
#include "../DockPanel/DockPanel.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void DockPanel::EnsureProperties()
	{
		if (!DockProperty)
		{
			DockProperty = winrt::DependencyProperty::RegisterAttached(
				L"Dock",
				winrt::xaml_typename<winrt::Dock>(),
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Dock::Left), &DockPanel::DockChanged });
		}
		if (!LastChildFillProperty)
		{
			LastChildFillProperty = winrt::DependencyProperty::Register(
				L"LastChildFill",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(true), &DockPanel::OnPropertyChanged });
		}
		if (!PaddingProperty)
		{
			PaddingProperty = winrt::DependencyProperty::Register(
				L"Padding",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Thickness{ 0, 0, 0, 0 }), &DockPanel::OnPropertyChanged });
		}
		if (!HorizontalSpacingProperty)
		{
			HorizontalSpacingProperty = winrt::DependencyProperty::Register(
				L"HorizontalSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &DockPanel::OnPropertyChanged });
		}
		if (!VerticalSpacingProperty)
		{
			VerticalSpacingProperty = winrt::DependencyProperty::Register(
				L"VerticalSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &DockPanel::OnPropertyChanged });
		}
	}
}
