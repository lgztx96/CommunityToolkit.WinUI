#pragma once

#include "BoolToVisibilityConverter.g.h"
#include "BoolToObjectConverter.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	struct BoolToVisibilityConverter : BoolToVisibilityConverterT<BoolToVisibilityConverter, BoolToObjectConverter>
	{
		BoolToVisibilityConverter();

		~BoolToVisibilityConverter();
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct BoolToVisibilityConverter : BoolToVisibilityConverterT<BoolToVisibilityConverter, implementation::BoolToVisibilityConverter>
	{
		BoolToVisibilityConverter()
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::EnsureProperties();
		}
	};
}
