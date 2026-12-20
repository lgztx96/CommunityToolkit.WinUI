#include "pch.h"
#include "winrt_module_imports.h"
#include "../SettingsControls/SettingsExpander/SettingsExpander.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SettingsExpander::EnsureProperties()
	{
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
				L"Header",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!DescriptionProperty)
		{
			DescriptionProperty = winrt::DependencyProperty::Register(
				L"Description",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!HeaderIconProperty)
		{
			HeaderIconProperty = winrt::DependencyProperty::Register(
				L"HeaderIcon",
				winrt::xaml_typename<winrt::IconElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ContentProperty)
		{
			ContentProperty = winrt::DependencyProperty::Register(
				L"Content",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ItemsHeaderProperty)
		{
			ItemsHeaderProperty = winrt::DependencyProperty::Register(
				L"ItemsHeader",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ItemsFooterProperty)
		{
			ItemsFooterProperty = winrt::DependencyProperty::Register(
				L"ItemsFooter",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!IsExpandedProperty)
		{
			IsExpandedProperty = winrt::DependencyProperty::Register(
						L"IsExpanded",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
						winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
				{
					auto self = winrt::get_self<SettingsExpander>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>());
				self->OnIsExpandedPropertyChanged(
					winrt::unbox_value<bool>(e.OldValue()), winrt::unbox_value<bool>(e.NewValue()));
			}));
		}
		if (!ItemsProperty)
		{
			ItemsProperty = winrt::DependencyProperty::Register(
				L"Items",
				winrt::xaml_typename<winrt::IVector<winrt::IInspectable>>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr, &SettingsExpander::OnItemsConnectedPropertyChanged));
		}
		if (!ItemsSourceProperty)
		{
			ItemsSourceProperty = winrt::DependencyProperty::Register(
				L"ItemsSource",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr, &SettingsExpander::OnItemsConnectedPropertyChanged));
		}
		if (!ItemTemplateProperty)
		{
			ItemTemplateProperty = winrt::DependencyProperty::Register(
				L"ItemTemplate",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ItemContainerStyleSelectorProperty)
		{
			ItemContainerStyleSelectorProperty = winrt::DependencyProperty::Register(
				L"ItemContainerStyleSelector",
				winrt::xaml_typename<winrt::StyleSelector>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsExpander>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
