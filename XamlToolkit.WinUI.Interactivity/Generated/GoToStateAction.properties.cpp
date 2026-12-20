#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/GoToStateAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void GoToStateAction::EnsureProperties()
	{
		if (!UseTransitionsProperty)
		{
			UseTransitionsProperty = winrt::DependencyProperty::Register(
				L"UseTransitions",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true)));
		}
		if (!StateNameProperty)
		{
			StateNameProperty = winrt::DependencyProperty::Register(
				L"StateName",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!TargetObjectProperty)
		{
			TargetObjectProperty = winrt::DependencyProperty::Register(
				L"TargetObject",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
