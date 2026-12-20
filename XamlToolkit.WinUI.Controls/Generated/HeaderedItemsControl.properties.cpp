#include "pch.h"
#include "winrt_module_imports.h"
#include "../HeaderedControls/HeaderedItemsControl/HeaderedItemsControl.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void HeaderedItemsControl::EnsureProperties()
	{
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
				L"Header",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(HeaderedItemsControl::OnHeaderChanged) });
		}
		if (!HeaderTemplateProperty)
		{
			HeaderTemplateProperty = winrt::DependencyProperty::Register(
				L"HeaderTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!FooterProperty)
		{
			FooterProperty = winrt::DependencyProperty::Register(
				L"Footer",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(HeaderedItemsControl::OnFooterChanged) });
		}
		if (!FooterTemplateProperty)
		{
			FooterTemplateProperty = winrt::DependencyProperty::Register(
				L"FooterTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
