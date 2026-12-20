#pragma once

#include "DataRow.g.h"
#include <xtk/ComponentProperties.h>

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct DataRow : DataRowT<DataRow>
	{
		DataRow();

		~DataRow();

		winrt::Size MeasureOverride(winrt::Size availableSize);

		winrt::Size ArrangeOverride(winrt::Size finalSize);

	private:
		winrt::Panel InitializeParentHeaderConnection();

		void DataRow_Unloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		winrt::Panel _parentPanel{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::DataTable _parentTable{ nullptr };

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
