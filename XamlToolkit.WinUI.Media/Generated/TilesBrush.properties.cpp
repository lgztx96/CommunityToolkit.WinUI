#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/TilesBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void TilesBrush::EnsureProperties()
	{
		if (!TextureUriProperty)
		{
			TextureUriProperty = winrt::DependencyProperty::Register(
				L"TextureUri",
				winrt::xaml_typename<winrt::Uri>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TilesBrush::OnDependencyPropertyChanged });
		}
		if (!DpiModeProperty)
		{
			DpiModeProperty = winrt::DependencyProperty::Register(
				L"DpiMode",
				winrt::xaml_typename<Media::DpiMode>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DpiMode::DisplayDpiWith96AsLowerBound), &TilesBrush::OnDependencyPropertyChanged });
		}
	}
}
