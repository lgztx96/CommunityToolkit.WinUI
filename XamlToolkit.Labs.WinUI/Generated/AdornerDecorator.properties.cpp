#include "pch.h"
#include "winrt_module_imports.h"
#include "../Adorners/AdornerDecorator.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void AdornerDecorator::EnsureProperties()
	{
		if (!ChildProperty)
		{
			ChildProperty = winrt::DependencyProperty::Register(
				L"Child",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
