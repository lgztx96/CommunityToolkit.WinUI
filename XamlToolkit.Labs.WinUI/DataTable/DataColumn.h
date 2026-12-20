#pragma once

#include "DataColumn.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct DataColumn : ReferenceTracker<DataColumn, DataColumnT>
	{
		static constexpr auto PartColumnSizer = L"PART_ColumnSizer";

		DataColumn();

		~DataColumn();

		static void EnsureProperties();

		bool CanResize() const;
		void CanResize(bool value);

		static GlobalDependencyProperty CanResizeProperty;

		winrt::GridLength DesiredWidth() const;
		void DesiredWidth(winrt::GridLength value);

		static GlobalDependencyProperty DesiredWidthProperty;

		wil::single_threaded_rw_property<double> MaxChildDesiredWidth;

		winrt::GridLength CurrentWidth() const;

		void OnApplyTemplate();

		void DataColumn_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void DataColumn_Unloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void ColumnSizer_ManipulationDelta(winrt::IInspectable const& sender, winrt::ManipulationDeltaRoutedEventArgs const& e);

		void ColumnSizer_ManipulationCompleted(winrt::IInspectable const& sender, winrt::ManipulationCompletedRoutedEventArgs const& e);

		void ColumnResizedByUserSizer();

	private:
		static void DesiredWidth_PropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		// Attaches (and, on unload, detaches) the column sizer: its TargetControl points back at this
		// column, so the pair has to be broken while the column can still be released.
		void AttachColumnSizer();

		void DetachColumnSizer();

		static inline winrt::GridLength StarLength = winrt::GridLength(1, winrt::GridUnitType::Star);

		winrt::GridLength _currentWidth;

		tracker_ref<winrt::XamlToolkit::WinUI::Controls::ContentSizer> _columnSizer{ this };
		winrt::weak_ref<winrt::XamlToolkit::Labs::WinUI::DataTable> _parent;

		winrt::event_token _columnSizerManipulationDeltaToken;
		winrt::event_token _columnSizerManipulationCompletedToken;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct DataColumn : DataColumnT<DataColumn, implementation::DataColumn>
	{
		DataColumn()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
