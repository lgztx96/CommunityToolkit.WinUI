#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/AcrylicBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void AcrylicBrush::EnsureProperties()
	{
		if (!BlurAmountProperty)
		{
			BlurAmountProperty = winrt::DependencyProperty::Register(
				L"BlurAmount",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &AcrylicBrush::OnBlurAmountPropertyChanged });
		}
		if (!TintColorProperty)
		{
			TintColorProperty = winrt::DependencyProperty::Register(
				L"TintColor",
				winrt::xaml_typename<winrt::Color>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Color{}), &AcrylicBrush::OnTintColorPropertyChanged });
		}
		if (!TintOpacityProperty)
		{
			TintOpacityProperty = winrt::DependencyProperty::Register(
				L"TintOpacity",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.5), &AcrylicBrush::OnTintOpacityPropertyChanged });
		}
		if (!TextureUriProperty)
		{
			TextureUriProperty = winrt::DependencyProperty::Register(
				L"TextureUri",
				winrt::xaml_typename<winrt::Uri>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &AcrylicBrush::OnTextureUriPropertyChanged });
		}
	}
}
