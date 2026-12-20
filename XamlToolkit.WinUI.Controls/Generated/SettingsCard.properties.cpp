#include "pch.h"
#include "winrt_module_imports.h"
#include "../SettingsControls/SettingsCard/SettingsCard.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SettingsCard::EnsureProperties()
	{
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
						L"Header",
						winrt::xaml_typename<winrt::IInspectable>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
						winrt::PropertyMetadata(nullptr, [](auto&& d, auto&& e)
				{
					auto self = winrt::get_self<SettingsCard>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>());
				self->OnHeaderPropertyChanged(e.OldValue().template as<winrt::IInspectable>(), e.NewValue().template as<winrt::IInspectable>());
			}));
		}
		if (!DescriptionProperty)
		{
			DescriptionProperty = winrt::DependencyProperty::Register(
						L"Description",
						winrt::xaml_typename<winrt::IInspectable>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
						winrt::PropertyMetadata(nullptr, [](auto&& d, auto&& e)
				{
					auto self = winrt::get_self<SettingsCard>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>());
				self->OnDescriptionPropertyChanged(e.OldValue().template as<winrt::IInspectable>(), e.NewValue().template as<winrt::IInspectable>());
			}));
		}
		if (!HeaderIconProperty)
		{
			HeaderIconProperty = winrt::DependencyProperty::Register(
						L"HeaderIcon",
						winrt::xaml_typename<winrt::IconElement>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
						winrt::PropertyMetadata(nullptr, [](auto&& d, auto&& e)
				{
					auto self = winrt::get_self<SettingsCard>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>());
				self->OnHeaderIconPropertyChanged(e.OldValue().template as<winrt::IconElement>(), e.NewValue().template as<winrt::IconElement>());
			}));
		}
		if (!ActionIconProperty)
		{
			ActionIconProperty = winrt::DependencyProperty::Register(
				L"ActionIcon",
				winrt::xaml_typename<winrt::IconElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ActionIconToolTipProperty)
		{
			ActionIconToolTipProperty = winrt::DependencyProperty::Register(
				L"ActionIconToolTip",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!IsClickEnabledProperty)
		{
			IsClickEnabledProperty = winrt::DependencyProperty::Register(
						L"IsClickEnabled",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
						winrt::PropertyMetadata(winrt::box_value(false), [](auto&& d, auto&& e)
				{
					auto self = winrt::get_self<SettingsCard>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>());
				self->OnIsClickEnabledPropertyChanged(e.OldValue().template as<bool>(), e.NewValue().template as<bool>());
			}));
		}
		if (!ContentAlignmentProperty)
		{
			ContentAlignmentProperty = winrt::DependencyProperty::Register(
				L"ContentAlignment",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::ContentAlignment>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::Controls::ContentAlignment::Right)));
		}
		if (!IsActionIconVisibleProperty)
		{
			IsActionIconVisibleProperty = winrt::DependencyProperty::Register(
						L"IsActionIconVisible",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::SettingsCard>(),
						winrt::PropertyMetadata(winrt::box_value(true), [](auto&& d, auto&& e)
				{
					auto self = winrt::get_self<SettingsCard>(d.template as<winrt::XamlToolkit::WinUI::Controls::SettingsCard>());
				self->OnIsActionIconVisiblePropertyChanged(e.OldValue().template as<bool>(), e.NewValue().template as<bool>());
			}));
		}
	}
}
