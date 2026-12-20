#pragma once

#include "Segmented.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include "SegmentedItem.h"
#include "SegmentedAutomationPeer.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::System;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct Segmented : ReferenceTracker<Segmented, SegmentedT>
	{
		Segmented();

		~Segmented();

		static void EnsureProperties();

		static GlobalDependencyProperty OrientationProperty;

		winrt::Microsoft::UI::Xaml::Controls::Orientation Orientation() const;

		void Orientation(winrt::Microsoft::UI::Xaml::Controls::Orientation const& value) const;

		winrt::Microsoft::UI::Xaml::Automation::Peers::AutomationPeer OnCreateAutomationPeer();

		void PrepareContainerForItemOverride(winrt::DependencyObject const& element, winrt::IInspectable const& item) const;

		winrt::DependencyObject GetContainerForItemOverride();

		bool IsItemItsOwnContainerOverride(winrt::IInspectable const& item);

		void OnApplyTemplate();

		static void Segmented_PreviewKeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e);

		void OnItemsChanged(winrt::IInspectable const& e);

		bool MoveFocus(int adjustment);

		winrt::XamlToolkit::WinUI::Controls::SegmentedItem GetCurrentContainerItem();

		static void OnSelectedIndexChanged(winrt::DependencyObject const& sender, winrt::DependencyProperty const& dp);

		static void OnOrientationChanged(winrt::DependencyObject const& sender, winrt::DependencyPropertyChangedEventArgs const& dp);

	private:
		int _internalSelectedIndex = -1;
		bool _hasLoaded = false;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct Segmented : SegmentedT<Segmented, implementation::Segmented>
	{
		Segmented()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
