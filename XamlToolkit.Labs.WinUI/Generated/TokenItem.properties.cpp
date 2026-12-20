#include "pch.h"
#include "winrt_module_imports.h"
#include "../TokenView/TokenItem.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void TokenItem::EnsureProperties()
	{
		if (!IsRemoveableProperty)
		{
			IsRemoveableProperty = winrt::DependencyProperty::Register(
						L"IsRemoveable",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenItem>(),
						winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
				{
					auto self = winrt::get_self<TokenItem>(d.template try_as<class_type>());
				auto oldValue = winrt::unbox_value<bool>(e.OldValue());
				auto newValue = winrt::unbox_value<bool>(e.NewValue());
				self->OnIsRemoveablePropertyChanged(oldValue, newValue);
			}));
		}
		if (!IconProperty)
		{
			IconProperty = winrt::DependencyProperty::Register(
						L"Icon",
						winrt::xaml_typename<winrt::IconElement>(),
						winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenItem>(),
						winrt::PropertyMetadata(nullptr, [](auto& d, auto& e)
				{
					auto self = winrt::get_self<TokenItem>(d.template try_as<class_type>());
				auto oldValue = e.OldValue().template try_as<winrt::IconElement>();
				auto newValue = e.NewValue().template try_as<winrt::IconElement>();
				self->OnIconPropertyChanged(oldValue, newValue);
			}));
		}
	}
}
