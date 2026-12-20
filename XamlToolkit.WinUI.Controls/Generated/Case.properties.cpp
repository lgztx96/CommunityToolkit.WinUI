#include "pch.h"
#include "winrt_module_imports.h"
#include "../SwitchPresenter/Case.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void Case::EnsureProperties()
	{
		if (!ContentProperty)
		{
			ContentProperty = winrt::Microsoft::UI::Xaml::DependencyProperty::Register(
				L"Content",
				winrt::xaml_typename<winrt::Windows::Foundation::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::Microsoft::UI::Xaml::PropertyMetadata{ nullptr });
		}
		if (!IsDefaultProperty)
		{
			IsDefaultProperty = winrt::Microsoft::UI::Xaml::DependencyProperty::Register(
				L"IsDefault",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::Microsoft::UI::Xaml::PropertyMetadata{ winrt::box_value(false) });
		}
		if (!ValueProperty)
		{
			ValueProperty = winrt::Microsoft::UI::Xaml::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::Windows::Foundation::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::Microsoft::UI::Xaml::PropertyMetadata{ nullptr });
		}
	}
}
