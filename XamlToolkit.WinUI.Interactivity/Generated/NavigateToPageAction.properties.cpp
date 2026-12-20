#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/NavigateToPageAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void NavigateToPageAction::EnsureProperties()
	{
		if (!TargetPageProperty)
		{
			TargetPageProperty = winrt::DependencyProperty::Register(
				L"TargetPage",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ParameterProperty)
		{
			ParameterProperty = winrt::DependencyProperty::Register(
				L"Parameter",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
