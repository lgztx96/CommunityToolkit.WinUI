#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/UIElementExtensions.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void UIElementExtensions::EnsureProperties()
	{
		if (!VisualFactoryProperty)
		{
			VisualFactoryProperty = winrt::DependencyProperty::RegisterAttached(
				L"VisualFactory",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Media::AttachedVisualFactoryBase>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Media::UIElementExtensions>(),
				winrt::PropertyMetadata(nullptr, &UIElementExtensions::OnVisualFactoryPropertyChanged));
		}
	}
}
