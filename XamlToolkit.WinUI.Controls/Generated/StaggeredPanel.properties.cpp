#include "pch.h"
#include "winrt_module_imports.h"
#include "../StaggeredPanel/StaggeredPanel.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void StaggeredPanel::EnsureProperties()
	{
		if (!DesiredColumnWidthProperty)
		{
			DesiredColumnWidthProperty = winrt::DependencyProperty::Register(
				L"DesiredColumnWidth",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(250.0), &StaggeredPanel::OnDesiredColumnWidthChanged });
		}
		if (!PaddingProperty)
		{
			PaddingProperty = winrt::DependencyProperty::Register(
				L"Padding",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Thickness{ 0, 0, 0, 0 }), &StaggeredPanel::OnPaddingChanged });
		}
		if (!ColumnSpacingProperty)
		{
			ColumnSpacingProperty = winrt::DependencyProperty::Register(
				L"ColumnSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &StaggeredPanel::OnPaddingChanged });
		}
		if (!RowSpacingProperty)
		{
			RowSpacingProperty = winrt::DependencyProperty::Register(
				L"RowSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &StaggeredPanel::OnPaddingChanged });
		}
	}
}
