#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorPicker/ColorPreviewer.h"

namespace winrt::XamlToolkit::WinUI::Controls::Primitives::implementation
{
	void ColorPreviewer::EnsureProperties()
	{
		if (!HsvColorProperty)
		{
			HsvColorProperty = winrt::DependencyProperty::Register(
						L"HsvColor",
						winrt::xaml_typename<winrt::XamlToolkit::WinUI::HsvColor>(),
						winrt::xaml_typename<class_type>(),
						winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::Helpers::ColorHelper::ToHsv(winrt::Microsoft::UI::Colors::Transparent())),
												[](auto& s, auto& e)
				{
					auto self = winrt::get_self<ColorPreviewer>(s.template as<class_type>());
				self->OnDependencyPropertyChanged(s, e);
			}));
		}
		if (!ShowAccentColorsProperty)
		{
			ShowAccentColorsProperty = winrt::DependencyProperty::Register(
						L"ShowAccentColors",
						winrt::xaml_typename<bool>(),
						winrt::xaml_typename<class_type>(),
						winrt::PropertyMetadata(winrt::box_value(true),
												[](auto& s, auto& e)
				{
					auto self = winrt::get_self<ColorPreviewer>(s.template as<class_type>());
				self->OnDependencyPropertyChanged(s, e);
			}));
		}
	}
}
