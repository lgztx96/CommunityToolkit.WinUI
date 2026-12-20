#include "pch.h"
#include "winrt_module_imports.h"
#include "../UniformGrid/UniformGrid.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void UniformGrid::EnsureProperties()
	{
		if (!AutoLayoutProperty)
		{
			AutoLayoutProperty = winrt::DependencyProperty::RegisterAttached(
				L"AutoLayout",
				winrt::xaml_typename<winrt::IReference<bool>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!ColumnsProperty)
		{
			ColumnsProperty = winrt::DependencyProperty::Register(
				L"Columns",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0), &UniformGrid::OnPropertyChanged });
		}
		if (!FirstColumnProperty)
		{
			FirstColumnProperty = winrt::DependencyProperty::Register(
				L"FirstColumn",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0), &UniformGrid::OnPropertyChanged });
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Orientation::Horizontal), &UniformGrid::OnPropertyChanged });
		}
		if (!RowsProperty)
		{
			RowsProperty = winrt::DependencyProperty::Register(
				L"Rows",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0), &UniformGrid::OnPropertyChanged });
		}
	}
}
