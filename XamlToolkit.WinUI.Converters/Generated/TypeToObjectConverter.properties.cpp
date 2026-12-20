#include "pch.h"
#include "winrt_module_imports.h"
#include "../TypeToObjectConverter.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	void TypeToObjectConverter::EnsureProperties()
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
		if (!TypeProperty)
		{
			TypeProperty = winrt::DependencyProperty::Register(
				L"Type",
				winrt::xaml_typename<winrt::TypeName>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::TypeName{ L"Object" }) });
		}
	}
}
