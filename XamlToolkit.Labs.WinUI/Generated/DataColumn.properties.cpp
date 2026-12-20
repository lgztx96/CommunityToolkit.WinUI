#include "pch.h"
#include "winrt_module_imports.h"
#include "../DataTable/DataColumn.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void DataColumn::EnsureProperties()
	{
		if (!CanResizeProperty)
		{
			CanResizeProperty = winrt::DependencyProperty::Register(
				L"CanResize",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!DesiredWidthProperty)
		{
			DesiredWidthProperty = winrt::DependencyProperty::Register(
				L"DesiredWidth",
				winrt::xaml_typename<winrt::GridLength>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::GridLengthHelper::Auto()), &DataColumn::DesiredWidth_PropertyChanged));
		}
	}
}
