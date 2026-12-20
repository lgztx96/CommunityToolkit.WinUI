#include "pch.h"
#include "winrt_module_imports.h"
#include "../StaggeredLayout/StaggeredLayout.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void StaggeredLayout::EnsureProperties()
	{
		if (!DesiredColumnWidthProperty)
		{
			DesiredColumnWidthProperty = winrt::DependencyProperty::Register(L"DesiredColumnWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(250.0), &StaggeredLayout::OnDependencyPropertyChanged));
		}
		if (!ItemsStretchProperty)
		{
			ItemsStretchProperty = winrt::DependencyProperty::Register(L"ItemsStretch",
				winrt::xaml_typename<StaggeredLayoutItemsStretch>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(StaggeredLayoutItemsStretch::None), &StaggeredLayout::OnDependencyPropertyChanged));
		}
		if (!ColumnSpacingProperty)
		{
			ColumnSpacingProperty = winrt::DependencyProperty::Register(L"ColumnSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &StaggeredLayout::OnDependencyPropertyChanged));
		}
		if (!RowSpacingProperty)
		{
			RowSpacingProperty = winrt::DependencyProperty::Register(L"RowSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &StaggeredLayout::OnDependencyPropertyChanged));
		}
	}
}
