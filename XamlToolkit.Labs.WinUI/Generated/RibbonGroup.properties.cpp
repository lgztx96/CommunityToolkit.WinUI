#include "pch.h"
#include "winrt_module_imports.h"
#include "../Ribbon/RibbonGroup.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void RibbonGroup::EnsureProperties()
	{
		if (!ContentProperty)
		{
			ContentProperty = winrt::DependencyProperty::Register(
				L"Content",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonGroup>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!LabelProperty)
		{
			LabelProperty = winrt::DependencyProperty::Register(
				L"Label",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::RibbonGroup>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
	}
}
