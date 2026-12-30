#pragma once

#include "CollectionVisibilityConverter.g.h"
#include "EmptyCollectionToObjectConverter.h"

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
	/// This class converts a collection size to visibility.
	/// </summary>
	struct CollectionVisibilityConverter : CollectionVisibilityConverterT<CollectionVisibilityConverter, EmptyCollectionToObjectConverter>
	{
		CollectionVisibilityConverter();

		~CollectionVisibilityConverter();
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct CollectionVisibilityConverter : CollectionVisibilityConverterT<CollectionVisibilityConverter, implementation::CollectionVisibilityConverter>
	{
		CollectionVisibilityConverter()
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::EnsureProperties();
		}
	};
}