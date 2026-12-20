#pragma once

#include "DataRow.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct DataRow : ReferenceTracker<DataRow, DataRowT>
	{
		DataRow();

		~DataRow();

		winrt::Size MeasureOverride(winrt::Size availableSize);

		winrt::Size ArrangeOverride(winrt::Size finalSize);

	private:
		winrt::Panel InitializeParentHeaderConnection();

		void DataRow_Unloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		tracker_ref<winrt::Panel> _parentPanel{ this };
		tracker_ref<winrt::XamlToolkit::Labs::WinUI::DataTable> _parentTable{ this };
		bool _isTreeView{ false };
		double _treePadding{ 0.0 };
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct DataRow : DataRowT<DataRow, implementation::DataRow>
	{
		DataRow()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
