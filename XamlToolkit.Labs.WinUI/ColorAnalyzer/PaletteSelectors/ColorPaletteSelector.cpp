#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ColorPaletteSelector.h"
#if __has_include("ColorPaletteSelector.g.cpp")
#include "ColorPaletteSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	ColorPaletteSelector::ColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorPaletteSelector::~ColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty ColorPaletteSelector::SelectedColorsProperty{ nullptr };

	GlobalDependencyProperty ColorPaletteSelector::MinColorCountProperty{ nullptr };

	winrt::IVector<winrt::Color> ColorPaletteSelector::SelectedColors()
	{
		return GetValue(SelectedColorsProperty()).try_as<winrt::IVector<winrt::Color>>();
	}

	void ColorPaletteSelector::SelectedColors(winrt::IVector<winrt::Color> const& value)
	{
		SetValue(SelectedColorsProperty(), value);
	}

	int32_t ColorPaletteSelector::MinColorCount()
	{
		return winrt::unbox_value<int32_t>(GetValue(MinColorCountProperty()));
	}

	void ColorPaletteSelector::MinColorCount(int32_t value)
	{
		SetValue(MinColorCountProperty(), winrt::box_value(value));
	}

	void ColorPaletteSelector::SelectColors(winrt::IIterable<PaletteColor> const& palette)
	{
		_palette = palette;
	}

	void ColorPaletteSelector::OnMinColorCountChanged(
		winrt::DependencyObject const& d,
		winrt::DependencyPropertyChangedEventArgs const&)
	{
		auto selector = d.try_as<ColorPaletteSelector>();
		if (!selector || !selector->_palette)
		{
			return;
		}

		selector->SelectColors(selector->_palette);
	}
}
