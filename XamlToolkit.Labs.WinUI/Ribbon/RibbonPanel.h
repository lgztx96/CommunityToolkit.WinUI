#pragma once

#include "RibbonPanel.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <limits>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct RibbonPanel : ReferenceTracker<RibbonPanel, RibbonPanelT>
	{
		static constexpr winrt::Size GroupAvailableSize{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };

		RibbonPanel();

		~RibbonPanel();

		winrt::Size MeasureOverride(winrt::Size availableSize);

		winrt::Size ArrangeOverride(winrt::Size finalSize);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct RibbonPanel : RibbonPanelT<RibbonPanel, implementation::RibbonPanel>
	{
	};
}
