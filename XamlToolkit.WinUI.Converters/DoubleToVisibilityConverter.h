#pragma once

#include "DoubleToVisibilityConverter.g.h"
#include "DoubleToObjectConverter.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	/// <summary>
	/// This class converts a double value into a Visibility enumeration.
	/// </summary>
	struct DoubleToVisibilityConverter : DoubleToVisibilityConverterT<DoubleToVisibilityConverter, DoubleToObjectConverter>
	{
		DoubleToVisibilityConverter()
		{
			TrueValue(winrt::box_value(winrt::Visibility::Visible));
			FalseValue(winrt::box_value(winrt::Visibility::Collapsed));
			NullValue(winrt::box_value(winrt::Visibility::Collapsed));
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct DoubleToVisibilityConverter : DoubleToVisibilityConverterT<DoubleToVisibilityConverter, implementation::DoubleToVisibilityConverter>
	{
	};
}