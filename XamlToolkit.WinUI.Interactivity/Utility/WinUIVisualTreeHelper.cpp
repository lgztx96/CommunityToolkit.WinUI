#include "pch.h"
#include "winrt_module_imports.h"
#include "WinUIVisualTreeHelper.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Media.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity
{
	winrt::DependencyObject WinUIVisualTreeHelper::GetParent(winrt::DependencyObject const& reference) const
	{
		return winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetParent(reference);
	}
}
