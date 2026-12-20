#include "pch.h"
#include "winrt_module_imports.h"
#include "../ConnectedAnimations/Connected.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Connected::EnsureProperties()
	{
		if (!KeyProperty)
		{
			KeyProperty = winrt::DependencyProperty::RegisterAttached(
				L"Key",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr, &Connected::OnKeyChanged));
		}
		if (!AnchorElementProperty)
		{
			AnchorElementProperty = winrt::DependencyProperty::RegisterAttached(
				L"AnchorElement",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr, &Connected::OnAnchorElementChanged));
		}
		if (!ListItemKeyProperty)
		{
			ListItemKeyProperty = winrt::DependencyProperty::RegisterAttached(
				L"ListItemKey",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr, &Connected::OnListItemKeyChanged));
		}
		if (!ListItemElementNameProperty)
		{
			ListItemElementNameProperty = winrt::DependencyProperty::RegisterAttached(
				L"ListItemElementName",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr, &Connected::OnListItemElementNameChanged));
		}
		if (!ConnectedAnimationHelperProperty)
		{
			ConnectedAnimationHelperProperty = winrt::DependencyProperty::RegisterAttached(
				L"ConnectedAnimationHelper",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!PageConnectedAnimationPropertiesProperty)
		{
			PageConnectedAnimationPropertiesProperty = winrt::DependencyProperty::RegisterAttached(
				L"PageConnectedAnimationProperties",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!PageCoordinatedAnimationElementsProperty)
		{
			PageCoordinatedAnimationElementsProperty = winrt::DependencyProperty::RegisterAttached(
				L"PageCoordinatedAnimationElements",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Connected>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
