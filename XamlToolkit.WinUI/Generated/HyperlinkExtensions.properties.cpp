#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Text/HyperlinkExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void HyperlinkExtensions::EnsureProperties()
	{
		if (!CommandProperty)
		{
			CommandProperty = DependencyProperty::RegisterAttached(
				L"Command",
				winrt::xaml_typename<winrt::ICommand>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::HyperlinkExtensions>(),
				winrt::PropertyMetadata(nullptr, OnCommandPropertyChanged));
		}
		if (!CommandParameterProperty)
		{
			CommandParameterProperty = DependencyProperty::RegisterAttached(
				L"CommandParameter",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::HyperlinkExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ClickEventTokenProperty)
		{
			ClickEventTokenProperty = DependencyProperty::RegisterAttached(
				L"ClickEventToken",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::HyperlinkExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
