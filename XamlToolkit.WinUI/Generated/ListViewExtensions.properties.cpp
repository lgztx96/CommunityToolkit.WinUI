#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/ListViewBase/ListViewExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void ListViewExtensions::EnsureProperties()
	{
		if (!ItemContainerStretchDirectionProperty)
		{
			ItemContainerStretchDirectionProperty = winrt::DependencyProperty::RegisterAttached(
				L"ItemContainerStretchDirection",
				winrt::xaml_typename<ItemContainerStretchDirection>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata{ nullptr, &ListViewExtensions::OnItemContainerStretchDirectionPropertyChanged });
		}
		if (!EventContextProperty)
		{
			EventContextProperty = winrt::DependencyProperty::RegisterAttached(
				L"EventContext",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!AlternateColorProperty)
		{
			AlternateColorProperty = winrt::DependencyProperty::RegisterAttached(
				L"AlternateColor",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata(nullptr, &ListViewExtensions::OnAlternateColorPropertyChanged));
		}
		if (!AlternateItemTemplateProperty)
		{
			AlternateItemTemplateProperty = winrt::DependencyProperty::RegisterAttached(
				L"AlternateItemTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata(nullptr, &ListViewExtensions::OnAlternateItemTemplatePropertyChanged));
		}
		if (!CommandProperty)
		{
			CommandProperty = winrt::DependencyProperty::RegisterAttached(
				L"Command",
				winrt::xaml_typename<winrt::ICommand>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata(nullptr, &ListViewExtensions::OnCommandPropertyChanged));
		}
		if (!CommandEventTokenProperty)
		{
			CommandEventTokenProperty = winrt::DependencyProperty::RegisterAttached(
				L"CommandEventToken",
				winrt::xaml_typename<winrt::event_token>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ListViewExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
