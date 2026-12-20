#include "pch.h"
#include "winrt_module_imports.h"
#include "../Styles/NavigationViewItemAttach.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void NavigationViewItemAttach::EnsureProperties()
	{
		if (!SelectedIconProperty)
		{
			SelectedIconProperty = winrt::DependencyProperty::RegisterAttached(
					L"SelectedIcon",
					winrt::xaml_typename<winrt::IInspectable>(),
					winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::NavigationViewItemAttach>(),
					winrt::PropertyMetadata(nullptr));
		}
		if (!ShowNotificationDotProperty)
		{
			ShowNotificationDotProperty = winrt::DependencyProperty::RegisterAttached(
					L"ShowNotificationDot",
					winrt::xaml_typename<bool>(),
					winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::NavigationViewItemAttach>(),
					winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!UnselectedIconProperty)
		{
			UnselectedIconProperty = winrt::DependencyProperty::RegisterAttached(
					L"UnselectedIcon",
					winrt::xaml_typename<winrt::IInspectable>(),
					winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::NavigationViewItemAttach>(),
					winrt::PropertyMetadata(nullptr));
		}
		if (!StaticIconVisibilityProperty)
		{
			StaticIconVisibilityProperty = winrt::DependencyProperty::RegisterAttached(
					L"StaticIconVisibility",
					winrt::xaml_typename<winrt::Visibility>(),
					winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::NavigationViewItemAttach>(),
					winrt::PropertyMetadata(winrt::box_value(winrt::Visibility::Collapsed)));
		}
	}
}
