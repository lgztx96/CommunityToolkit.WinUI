#pragma once

#include "StringVisibilityConverter.g.h"
#include "EmptyStringToObjectConverter.h"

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
	/// This class converts a string value into a Visibility value (if the value is null or empty returns a collapsed value).
	/// </summary>
	struct StringVisibilityConverter : StringVisibilityConverterT<StringVisibilityConverter, EmptyStringToObjectConverter>
	{
		StringVisibilityConverter();

		~StringVisibilityConverter();
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct StringVisibilityConverter : StringVisibilityConverterT<StringVisibilityConverter, implementation::StringVisibilityConverter>
	{
		StringVisibilityConverter()
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::EnsureProperties();
		}
	};
}