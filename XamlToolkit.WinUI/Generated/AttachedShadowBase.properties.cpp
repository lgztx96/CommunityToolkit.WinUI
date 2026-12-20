#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Shadows/AttachedShadowBase.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void AttachedShadowBase::EnsureProperties()
	{
		if (!ShadowElementContextProperty)
		{
			ShadowElementContextProperty = winrt::DependencyProperty::RegisterAttached(
				L"ShadowElementContext",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::AttachedShadowBase>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!BlurRadiusProperty)
		{
			BlurRadiusProperty = winrt::DependencyProperty::Register(
				L"BlurRadius",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(12.0), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
		if (!ColorProperty)
		{
			ColorProperty = winrt::DependencyProperty::Register(
				L"Color",
				winrt::xaml_typename<winrt::Color>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::Microsoft::UI::Colors::Black()), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
		if (!OffsetProperty)
		{
			OffsetProperty = winrt::DependencyProperty::Register(
				L"Offset",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(L""), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
		if (!OpacityProperty)
		{
			OpacityProperty = winrt::DependencyProperty::Register(
				L"Opacity",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(1.0), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
	}
}
