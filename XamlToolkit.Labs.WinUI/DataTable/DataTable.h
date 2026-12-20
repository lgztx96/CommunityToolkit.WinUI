#pragma once
#include <xtk/ComponentProperties.h>

#include "DataTable.g.h"
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <set>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct DataTable : ReferenceTracker<DataTable, DataTableT>
	{
		DataTable();

		~DataTable();

		static void EnsureProperties();

		// TODO: We should cache this result and update if column properties change
		bool IsAnyColumnAuto();

		// TODO: Check with Sergio if there's a better structure here, as I don't need a Dictionary like ConditionalWeakTable
		std::set<winrt::XamlToolkit::Labs::WinUI::DataRow>& Rows();

		void ColumnResized();

		//// TODO: Would we want this named 'Spacing' instead if we support an Orientation in the future for columns being items instead of rows?
		double ColumnSpacing() const;
		void ColumnSpacing(double value);

		static GlobalDependencyProperty ColumnSpacingProperty;

		winrt::Size MeasureOverride(winrt::Size availableSize);

		winrt::Size ArrangeOverride(winrt::Size finalSize);

	private:
		std::set<winrt::XamlToolkit::Labs::WinUI::DataRow> _rows;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct DataTable : DataTableT<DataTable, implementation::DataTable>
	{
		DataTable()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
