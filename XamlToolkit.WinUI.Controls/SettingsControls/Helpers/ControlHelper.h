#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.Metadata.h>
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation::Metadata;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Controls
{
	struct ControlHelpers
	{
		static bool IsXamlRootAvailable()
		{
			return winrt::ApiInformation::IsPropertyPresent(winrt::name_of<winrt::UIElement>(), L"XamlRoot");
		}
	};
}
