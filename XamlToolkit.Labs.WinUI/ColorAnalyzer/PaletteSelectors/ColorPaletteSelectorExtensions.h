#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Windows::UI;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct ColorPaletteSelectorExtensions
	{
		static winrt::IVector<winrt::Color> EnsureMinColorCount(
			winrt::IVector<winrt::Color> colors, uint32_t minCount, uint32_t index = 0)
		{
			// If we already have enough colors, do nothing.
			auto count = colors.Size();
			if (count >= minCount)
				return colors;

			auto nthColor = colors.GetAt(index);
			while (count < minCount)
			{
				colors.Append(nthColor);
				++count;
			}

			return colors;
		}
	};
}
