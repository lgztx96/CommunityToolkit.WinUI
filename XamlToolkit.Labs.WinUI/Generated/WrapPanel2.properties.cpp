#include "pch.h"
#include "winrt_module_imports.h"
#include "../WrapPanel2/WrapPanel2.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void WrapPanel2::EnsureProperties()
	{
		if (!LayoutLengthProperty)
		{
			LayoutLengthProperty = winrt::DependencyProperty::RegisterAttached(
				L"LayoutLength",
				winrt::xaml_typename<GridLength>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(GridLengthHelper::Auto()) });
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<Controls::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(Controls::Orientation::Horizontal), &WrapPanel2::OnPropertyChanged });
		}
		if (!ItemSpacingProperty)
		{
			ItemSpacingProperty = winrt::DependencyProperty::Register(
				L"ItemSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &WrapPanel2::OnPropertyChanged });
		}
		if (!LineSpacingProperty)
		{
			LineSpacingProperty = winrt::DependencyProperty::Register(
				L"LineSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &WrapPanel2::OnPropertyChanged });
		}
		if (!ItemsJustificationProperty)
		{
			ItemsJustificationProperty = winrt::DependencyProperty::Register(
				L"ItemsJustification",
				winrt::xaml_typename<WrapPanelItemsJustification>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(WrapPanelItemsJustification::Start), &WrapPanel2::OnPropertyChanged });
		}
		if (!ItemsStretchProperty)
		{
			ItemsStretchProperty = winrt::DependencyProperty::Register(
				L"ItemsStretch",
				winrt::xaml_typename<WrapPanelItemsStretch>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(WrapPanelItemsStretch::None), &WrapPanel2::OnPropertyChanged });
		}
	}
}
