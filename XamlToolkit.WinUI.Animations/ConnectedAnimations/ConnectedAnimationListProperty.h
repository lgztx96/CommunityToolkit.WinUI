#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt::XamlToolkit::WinUI::Animations
{
	/// <summary>
	/// Internal class for connected animation list property.
	/// </summary>
	struct ConnectedAnimationListProperty
	{
		winrt::hstring ElementName;
		winrt::Microsoft::UI::Xaml::Controls::ListViewBase ListViewBase{ nullptr };
	};
}
