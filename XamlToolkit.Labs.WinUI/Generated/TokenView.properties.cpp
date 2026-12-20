#include "pch.h"
#include "winrt_module_imports.h"
#include "../TokenView/TokenView.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void TokenView::EnsureProperties()
	{
		if (!IsWrappedProperty)
		{
			IsWrappedProperty = winrt::DependencyProperty::Register(
						L"IsWrapped",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenView>(),
						winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
				{
					auto self = winrt::get_self<TokenView>(d.template try_as<class_type>());
				auto oldValue = winrt::unbox_value<bool>(e.OldValue());
				auto newValue = winrt::unbox_value<bool>(e.NewValue());
				self->OnIsWrappedPropertyChanged(oldValue, newValue);
			}));
		}
		if (!CanRemoveTokensProperty)
		{
			CanRemoveTokensProperty = winrt::DependencyProperty::Register(
						L"CanRemoveTokens",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenView>(),
						winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
				{
					auto self = winrt::get_self<TokenView>(d.template try_as<class_type>());
				auto oldValue = winrt::unbox_value<bool>(e.OldValue());
				auto newValue = winrt::unbox_value<bool>(e.NewValue());
				self->OnCanRemoveTokensPropertyChanged(oldValue, newValue);
			}));
		}
	}
}
