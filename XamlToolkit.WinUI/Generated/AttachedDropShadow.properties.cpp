#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Shadows/AttachedDropShadow.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void AttachedDropShadow::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::implementation::AttachedShadowBase::EnsureProperties();
		if (!IsMaskedProperty)
		{
			IsMaskedProperty = winrt::DependencyProperty::Register(
				L"IsMasked",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(true), &AttachedDropShadow::OnDependencyPropertyChanged });
		}
		if (!CornerRadiusProperty)
		{
			CornerRadiusProperty = winrt::DependencyProperty::Register(
				L"CornerRadius",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(4.0), &AttachedDropShadow::OnDependencyPropertyChanged });
		}
		if (!CastToProperty)
		{
			CastToProperty = winrt::DependencyProperty::Register(
				L"CastTo",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &AttachedDropShadow::OnCastToPropertyChanged });
		}
	}
}
