#include "pch.h"
#include "winrt_module_imports.h"
#include "../TokenizingTextBox/TokenizingTextBoxItem.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void TokenizingTextBoxItem::EnsureProperties()
	{
		if (!ClearButtonStyleProperty)
		{
			ClearButtonStyleProperty = winrt::DependencyProperty::Register(
				L"ClearButtonStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Visibility::Collapsed) });
		}
	}
}
