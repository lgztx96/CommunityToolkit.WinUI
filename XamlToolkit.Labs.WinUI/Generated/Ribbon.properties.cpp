#include "pch.h"
#include "winrt_module_imports.h"
#include "../Ribbon/Ribbon.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void Ribbon::EnsureProperties()
	{
		if (!ScrollStepProperty)
		{
			ScrollStepProperty = winrt::DependencyProperty::Register(
				L"ScrollStep",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::Ribbon>(),
				winrt::PropertyMetadata{ winrt::box_value(20.0) });
		}
		if (!OptionsFlyoutProperty)
		{
			OptionsFlyoutProperty = winrt::DependencyProperty::Register(
				L"OptionsFlyout",
				winrt::xaml_typename<winrt::FlyoutBase>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::Ribbon>(),
				winrt::PropertyMetadata{ nullptr, &Ribbon::OnOptionsFlyoutPropertyChanged });
		}
		if (!OptionsAccessibleNameProperty)
		{
			OptionsAccessibleNameProperty = winrt::DependencyProperty::Register(
				L"OptionsAccessibleName",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::Ribbon>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
		if (!OptionsAccessKeyProperty)
		{
			OptionsAccessKeyProperty = winrt::DependencyProperty::Register(
				L"OptionsAccessKey",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::Ribbon>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
	}
}
