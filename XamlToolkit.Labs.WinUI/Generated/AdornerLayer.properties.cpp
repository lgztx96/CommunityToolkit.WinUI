#include "pch.h"
#include "winrt_module_imports.h"
#include "../Adorners/AdornerLayer.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void AdornerLayer::EnsureProperties()
	{
		if (!XamlProperty)
		{
			XamlProperty = winrt::DependencyProperty::RegisterAttached(
				L"Xaml",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &AdornerLayer::OnXamlPropertyChanged });
		}
	}
}
