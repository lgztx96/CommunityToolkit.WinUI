#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/ChangeDependencyPropertyAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void ChangeDependencyPropertyAction::EnsureProperties()
	{
		if (!TargetObjectProperty)
		{
			TargetObjectProperty = winrt::DependencyProperty::Register(
				L"TargetObject",
				winrt::xaml_typename<winrt::DependencyObject>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
