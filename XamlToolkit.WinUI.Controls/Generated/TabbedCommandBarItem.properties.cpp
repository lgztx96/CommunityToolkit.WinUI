#include "pch.h"
#include "winrt_module_imports.h"
#include "../TabbedCommandBar/TabbedCommandBarItem.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void TabbedCommandBarItem::EnsureProperties()
	{
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
				L"Header",
				winrt::xaml_typename<winrt::Windows::Foundation::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
		if (!IsContextualProperty)
		{
			IsContextualProperty = winrt::DependencyProperty::Register(
				L"IsContextual",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false) });
		}
		if (!OverflowButtonAlignmentProperty)
		{
			OverflowButtonAlignmentProperty = winrt::DependencyProperty::Register(
				L"OverflowButtonAlignment",
				winrt::xaml_typename<winrt::HorizontalAlignment>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::HorizontalAlignment::Left) });
		}
		if (!CommandAlignmentProperty)
		{
			CommandAlignmentProperty = winrt::DependencyProperty::Register(
				L"CommandAlignment",
				winrt::xaml_typename<winrt::HorizontalAlignment>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::HorizontalAlignment::Stretch) });
		}
	}
}
