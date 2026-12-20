// Copyright (c) Microsoft Corporation and Contributors.
// Licensed under the MIT License.

#pragma once

#include "StaggeredLayout.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include "StaggeredLayoutState.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <memory>
#include <span>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Interop;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct StaggeredLayout : ReferenceTracker<StaggeredLayout, StaggeredLayoutT>
	{
		StaggeredLayout();

		~StaggeredLayout();

		static void EnsureProperties();

		double DesiredColumnWidth() const;
		void DesiredColumnWidth(double value);

		void ColumnSpacing(double value);
		double ColumnSpacing() const;

		void RowSpacing(double value);
		double RowSpacing() const;

		StaggeredLayoutItemsStretch ItemsStretch() const;
		void ItemsStretch(StaggeredLayoutItemsStretch value);

#pragma region IVirtualizingLayoutOverrides
		void InitializeForContextCore(winrt::VirtualizingLayoutContext const& context);
		void UninitializeForContextCore(winrt::VirtualizingLayoutContext const& context);
		winrt::Size MeasureOverride(
			winrt::VirtualizingLayoutContext const& context,
			winrt::Size const& availableSize);
		winrt::Size ArrangeOverride(
			winrt::VirtualizingLayoutContext const& context,
			winrt::Size const& finalSize);
		void OnItemsChangedCore(
			winrt::VirtualizingLayoutContext const& context,
			winrt::IInspectable const& source,
			winrt::Microsoft::UI::Xaml::Interop::NotifyCollectionChangedEventArgs const& args);
#pragma endregion

		static void OnDependencyPropertyChanged(winrt::DependencyObject const& sender, winrt::DependencyPropertyChangedEventArgs const& args);

		static inline GlobalDependencyProperty DesiredColumnWidthProperty;

		static inline GlobalDependencyProperty ItemsStretchProperty;

		static inline GlobalDependencyProperty ColumnSpacingProperty;

		static inline GlobalDependencyProperty RowSpacingProperty;

	private:
		static int GetColumnIndex(std::span<const double> columnHeights);

		winrt::com_ptr<StaggeredLayoutState> GetAsStackState(winrt::IInspectable const& state)
		{
			return winrt::get_self<StaggeredLayoutState>(state)->get_strong();
		}
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct StaggeredLayout : StaggeredLayoutT<StaggeredLayout, implementation::StaggeredLayout>
	{
		StaggeredLayout()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
