#pragma once

#include "TabbedCommandBar.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Media::Animation;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct TabbedCommandBar : TabbedCommandBarT<TabbedCommandBar>
	{
		static constexpr auto ContentPartName = L"PART_TabbedCommandBarContent";
		static constexpr auto ContentBorderPartName = L"PART_TabbedCommandBarContentBorder";
		static constexpr auto TabChangedStoryboardPartName = L"TabChangedStoryboard";

		TabbedCommandBar();

		~TabbedCommandBar();

		void OnApplyTemplate();

	private:
		void TabbedCommandBar_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void SelectedItemChanged(winrt::NavigationView const& sender, winrt::NavigationViewSelectionChangedEventArgs const& args);

		void SelectedItemVisibilityChanged(winrt::DependencyObject const& sender, winrt::DependencyProperty const& dp);

	private:
		winrt::ContentControl _tabbedCommandBarContent{ nullptr };
		winrt::Border _tabbedCommandBarContentBorder{ nullptr };
		winrt::Storyboard _tabChangedStoryboard{ nullptr };

		winrt::XamlToolkit::WinUI::Controls::TabbedCommandBarItem _previousSelectedItem{ nullptr };
		int64_t _visibilityChangedToken{ 0 };
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TabbedCommandBar : TabbedCommandBarT<TabbedCommandBar, implementation::TabbedCommandBar>
	{
	};
}
