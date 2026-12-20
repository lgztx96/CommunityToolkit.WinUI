#include "pch.h"
#include "winrt_module_imports.h"
#include "../TokenizingTextBox/PretokenStringContainer.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void PretokenStringContainer::EnsureProperties()
	{
		if (!TextProperty)
		{
			TextProperty = winrt::DependencyProperty::Register(
				L"Text",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(L"")));
		}
	}
}
