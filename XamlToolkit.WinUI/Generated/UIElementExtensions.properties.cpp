#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Element/UIElementExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void UIElementExtensions::EnsureProperties()
	{
		if (!ClipToBoundsProperty)
		{
			ClipToBoundsProperty = winrt::DependencyProperty::RegisterAttached(
				L"ClipToBounds",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<XamlToolkit::WinUI::UIElementExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(false), &UIElementExtensions::OnClipToBoundsPropertyChanged));
		}
		if (!CursorProperty)
		{
			CursorProperty = winrt::DependencyProperty::RegisterAttached(
				L"Cursor",
				winrt::xaml_typename<winrt::InputSystemCursorShape>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::UIElementExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::InputSystemCursorShape::Arrow), &UIElementExtensions::CursorChanged));
		}
	}
}
