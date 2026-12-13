#pragma once

#include "RectExtensions.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct RectExtensions
	{
		static bool IntersectsWith(winrt::Rect rect1, winrt::Rect rect2);

		static winrt::Size ToSize(winrt::Rect rect) noexcept;

		static winrt::Rect Transform(winrt::Rect rectangle, winrt::Matrix const& matrix);
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct RectExtensions : RectExtensionsT<RectExtensions, implementation::RectExtensions>
	{
	};
}
