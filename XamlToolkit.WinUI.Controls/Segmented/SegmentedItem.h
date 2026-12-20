#pragma once

#include "SegmentedItem.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct SegmentedItem : ReferenceTracker<SegmentedItem, SegmentedItemT>
	{
		static constexpr auto IconLeftState = L"IconLeft";
		static constexpr auto IconTopState = L"IconTop";
		static constexpr auto IconOnlyState = L"IconOnly";
		static constexpr auto ContentOnlyState = L"ContentOnly";
		static constexpr auto HorizontalState = L"Horizontal";
		static constexpr auto VerticalState = L"Vertical";

		SegmentedItem();

		~SegmentedItem();

		static void EnsureProperties();

		void OnApplyTemplate();

		static void OnVisibilityChanged(winrt::DependencyObject const& sender, winrt::DependencyProperty const& dp);

		void OnContentChanged(winrt::IInspectable const& oldContent, winrt::IInspectable const& newContent);

		void OnIconPropertyChanged(winrt::IconElement const& oldValue, winrt::IconElement const& newValue);

		void UpdateOrientation(winrt::Orientation orientation);

		void UpdateVisualStates();

		winrt::IconElement Icon() const;

		void Icon(winrt::IconElement const& value);

		static GlobalDependencyProperty IconProperty;

	private:
		bool _isVertical = false;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct SegmentedItem : SegmentedItemT<SegmentedItem, implementation::SegmentedItem>
	{
		SegmentedItem()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
