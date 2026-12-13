#pragma once

#include "ConnectedAnimationListProperty.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <vector>
#endif

namespace winrt::XamlToolkit::WinUI::Animations
{
	/// <summary>
	/// Internal class for connected animation properties.
	/// </summary>
	struct ConnectedAnimationProperties
	{
		winrt::hstring Key;
		winrt::Microsoft::UI::Xaml::UIElement Element{ nullptr };
		std::vector<ConnectedAnimationListProperty> ListAnimProperties;

		bool IsListAnimation() const noexcept
		{
			return !ListAnimProperties.empty();
		}
	};
}
