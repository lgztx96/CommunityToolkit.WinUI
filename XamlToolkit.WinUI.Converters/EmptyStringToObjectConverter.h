#pragma once

#include "EmptyStringToObjectConverter.g.h"
#include "EmptyObjectToObjectConverter.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	/// <summary>
	/// This class converts a string value into a an object (if the value is null or empty returns the false value).
	/// Can be used to bind a visibility, a color or an image to the value of a string.
	/// </summary>
	struct EmptyStringToObjectConverter : EmptyStringToObjectConverterT<EmptyStringToObjectConverter, EmptyObjectToObjectConverter>
	{
		EmptyStringToObjectConverter();

		~EmptyStringToObjectConverter();

	protected:
		/// <summary>
		/// Checks string for emptiness.
		/// </summary>
		/// <param name="value">Value to be checked.</param>
		/// <returns>True if value is null or empty string, false otherwise.</returns>
		bool CheckValueIsEmpty(winrt::IInspectable const& value) const noexcept override;
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct EmptyStringToObjectConverter : EmptyStringToObjectConverterT<EmptyStringToObjectConverter, implementation::EmptyStringToObjectConverter>
	{
		EmptyStringToObjectConverter()
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::EnsureProperties();
		}
	};
}