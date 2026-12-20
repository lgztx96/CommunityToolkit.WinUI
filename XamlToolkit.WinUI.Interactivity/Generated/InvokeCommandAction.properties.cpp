#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/InvokeCommandAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void InvokeCommandAction::EnsureProperties()
	{
		if (!CommandProperty)
		{
			CommandProperty = winrt::DependencyProperty::Register(
				L"Command",
				winrt::xaml_typename<winrt::ICommand>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!CommandParameterProperty)
		{
			CommandParameterProperty = winrt::DependencyProperty::Register(
				L"CommandParameter",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!InputConverterProperty)
		{
			InputConverterProperty = winrt::DependencyProperty::Register(
				L"InputConverter",
				winrt::xaml_typename<winrt::IValueConverter>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!InputConverterParameterProperty)
		{
			InputConverterParameterProperty = winrt::DependencyProperty::Register(
				L"InputConverterParameter",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!InputConverterLanguageProperty)
		{
			InputConverterLanguageProperty = winrt::DependencyProperty::Register(
				L"InputConverterLanguage",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(L"")));
		}
	}
}
