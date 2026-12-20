#include "pch.h"
#include "winrt_module_imports.h"
#include "../EmptyObjectToObjectConverter.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	void EmptyObjectToObjectConverter::EnsureProperties()
	{
		if (!NotEmptyValueProperty)
		{
			NotEmptyValueProperty = winrt::DependencyProperty::Register(
				L"NotEmptyValue",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!EmptyValueProperty)
		{
			EmptyValueProperty = winrt::DependencyProperty::Register(
				L"EmptyValue",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
