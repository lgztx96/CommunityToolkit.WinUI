#include "pch.h"
#include "winrt_module_imports.h"
#include "../DataTable/DataTable.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void DataTable::EnsureProperties()
	{
		if (!ColumnSpacingProperty)
		{
			ColumnSpacingProperty = winrt::DependencyProperty::Register(
				L"ColumnSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0)));
		}
	}
}
