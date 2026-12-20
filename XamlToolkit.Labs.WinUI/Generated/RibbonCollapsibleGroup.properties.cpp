#include "pch.h"
#include "winrt_module_imports.h"
#include "../Ribbon/RibbonCollapsibleGroup.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void RibbonCollapsibleGroup::EnsureProperties()
	{
		::winrt::XamlToolkit::Labs::WinUI::implementation::RibbonGroup::EnsureProperties();
		if (!IconSourceProperty)
		{
			IconSourceProperty = winrt::DependencyProperty::Register(
				L"IconSource",
				winrt::xaml_typename<winrt::IconSource>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!StateProperty)
		{
			StateProperty = winrt::DependencyProperty::Register(
				L"State",
				winrt::xaml_typename<winrt::Visibility>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Visibility::Visible), &RibbonCollapsibleGroup::OnStatePropertyChanged });
		}
		if (!AutoCloseFlyoutProperty)
		{
			AutoCloseFlyoutProperty = winrt::DependencyProperty::Register(
				L"AutoCloseFlyout",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ winrt::box_value(true) });
		}
		if (!PriorityProperty)
		{
			PriorityProperty = winrt::DependencyProperty::Register(
				L"Priority",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ winrt::box_value(0) });
		}
		if (!CollapsedAccessKeyProperty)
		{
			CollapsedAccessKeyProperty = winrt::DependencyProperty::Register(
				L"CollapsedAccessKey",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
		if (!RequestedWidthsProperty)
		{
			RequestedWidthsProperty = winrt::DependencyProperty::Register(
				L"RequestedWidths",
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::DoubleVector>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonCollapsibleGroup>(),
				winrt::PropertyMetadata{ nullptr, &RibbonCollapsibleGroup::OnRequestedWidthsChanged });
		}
	}
}
