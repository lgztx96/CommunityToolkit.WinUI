#pragma once

#include "ColorPaletteSelector.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct ColorPaletteSelector : ReferenceTracker<ColorPaletteSelector, ColorPaletteSelectorT>
	{
		ColorPaletteSelector();

		~ColorPaletteSelector();

		static void EnsureProperties();

		static GlobalDependencyProperty SelectedColorsProperty;

		static GlobalDependencyProperty MinColorCountProperty;

		winrt::IVector<winrt::Color> SelectedColors();

	protected:
		void SelectedColors(winrt::IVector<winrt::Color> const& value);

	public:
		int32_t MinColorCount();
		void MinColorCount(int32_t value);

		virtual void SelectColors(winrt::IIterable<PaletteColor> const& palette);

	private:
		static void OnMinColorCountChanged(
			winrt::DependencyObject const& d,
			winrt::DependencyPropertyChangedEventArgs const& e);

	protected:
		winrt::IIterable<PaletteColor> _palette{ nullptr };
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct ColorPaletteSelector : ColorPaletteSelectorT<ColorPaletteSelector, implementation::ColorPaletteSelector>
	{
		ColorPaletteSelector()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
