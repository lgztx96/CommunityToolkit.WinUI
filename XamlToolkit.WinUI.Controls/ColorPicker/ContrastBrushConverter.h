#pragma once

#include "ContrastBrushConverter.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct ContrastBrushConverter : ContrastBrushConverterT<ContrastBrushConverter>
	{
		static constexpr uint8_t AlphaThreshold = 128;

		ContrastBrushConverter();

		~ContrastBrushConverter();

		winrt::IInspectable Convert(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language);

		winrt::IInspectable ConvertBack(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language);

	private:
		bool UseLightContrastColor(winrt::Color displayedColor) const;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct ContrastBrushConverter : ContrastBrushConverterT<ContrastBrushConverter, implementation::ContrastBrushConverter>
	{
	};
}
