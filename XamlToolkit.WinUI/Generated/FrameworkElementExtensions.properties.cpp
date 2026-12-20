#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Element/FrameworkElementExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void FrameworkElementExtensions::EnsureProperties()
	{
		if (!AncestorProperty)
		{
			AncestorProperty = winrt::DependencyProperty::RegisterAttached(
				L"Ancestor",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::FrameworkElementExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!AncestorTypeProperty)
		{
			AncestorTypeProperty = winrt::DependencyProperty::RegisterAttached(
				L"AncestorType",
				winrt::xaml_typename<winrt::TypeName>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::FrameworkElementExtensions>(),
				winrt::PropertyMetadata(nullptr, &FrameworkElementExtensions::AncestorType_PropertyChanged));
		}
		if (!AncestorTrackerProperty)
		{
			AncestorTrackerProperty = winrt::DependencyProperty::RegisterAttached(
				L"AncestorTracker",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::FrameworkElementExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
