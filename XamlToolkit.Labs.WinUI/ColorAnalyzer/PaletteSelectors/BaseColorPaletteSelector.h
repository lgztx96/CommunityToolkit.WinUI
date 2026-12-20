#pragma once
#include <xtk/ComponentProperties.h>
#include "BaseColorPaletteSelector.g.h"
#include "ColorPaletteSelector.h"
#include "../ColorExtensions.h"
#include "ColorPaletteSelectorExtensions.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <algorithm>
#include <vector>
#endif

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct BaseColorPaletteSelector : BaseColorPaletteSelectorT<BaseColorPaletteSelector, implementation::ColorPaletteSelector>
	{
		BaseColorPaletteSelector();

		~BaseColorPaletteSelector();

		void SelectColors(winrt::Windows::Foundation::Collections::IIterable<PaletteColor> const& palette) override
		{
			// Get base color
			std::vector<winrt::Windows::UI::Color> colors;
			for (const auto& item : wil::batched_range(palette))
			{
				colors.push_back(item.Color);
			}

			std::sort(colors.begin(), colors.end(), [](const auto& a, const auto& b)
			{
				return ColorExtensions::FindColorfulness(a) < ColorExtensions::FindColorfulness(b);
			});

			auto result = single_threaded_vector<winrt::Windows::UI::Color>(std::move(colors));

			ColorPaletteSelectorExtensions::EnsureMinColorCount(result, MinColorCount());

			SelectedColors(result);
		}
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct BaseColorPaletteSelector : BaseColorPaletteSelectorT<BaseColorPaletteSelector, implementation::BaseColorPaletteSelector>
	{
		BaseColorPaletteSelector()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
