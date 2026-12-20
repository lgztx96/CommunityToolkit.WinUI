#include "pch.h"
#include "winrt_module_imports.h"
#include "../DoubleToObjectConverter.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	void DoubleToObjectConverter::EnsureProperties()
	{
		if (!TrueValueProperty)
		{
			TrueValueProperty = winrt::DependencyProperty::Register(
				L"TrueValue",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!FalseValueProperty)
		{
			FalseValueProperty = winrt::DependencyProperty::Register(
				L"FalseValue",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!NullValueProperty)
		{
			NullValueProperty = winrt::DependencyProperty::Register(
				L"NullValue",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!GreaterThanProperty)
		{
			GreaterThanProperty = winrt::DependencyProperty::Register(
				L"GreaterThan",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(std::numeric_limits<double>::quiet_NaN()) });
		}
		if (!LessThanProperty)
		{
			LessThanProperty = winrt::DependencyProperty::Register(
				L"LessThan",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(std::numeric_limits<double>::quiet_NaN()) });
		}
	}
}
