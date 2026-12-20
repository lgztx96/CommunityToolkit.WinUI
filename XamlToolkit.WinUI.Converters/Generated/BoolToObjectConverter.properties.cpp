#include "pch.h"
#include "winrt_module_imports.h"
#include "../BoolToObjectConverter.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	void BoolToObjectConverter::EnsureProperties()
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
	}
}
