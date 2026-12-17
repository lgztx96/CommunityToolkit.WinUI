
// Copyright (c) Microsoft Corporation and Contributors.
// Licensed under the MIT License.

#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#include <limits>
#include <unordered_set>
#endif
#include "StaggeredLayout.h"
#if __has_include("StaggeredLayout.g.cpp")
#include "StaggeredLayout.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "StaggeredItem.h"

#ifdef min
#undef min
#endif

#ifdef max
#undef max
#endif

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	StaggeredLayout::StaggeredLayout()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StaggeredLayout::~StaggeredLayout()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void StaggeredLayout::ColumnSpacing(double value)
	{
		SetValue(ColumnSpacingProperty(), winrt::box_value(value));
	}

	double StaggeredLayout::ColumnSpacing() const
	{
		return winrt::unbox_value<double>(GetValue(ColumnSpacingProperty()));
	}

	void StaggeredLayout::RowSpacing(double value)
	{
		SetValue(RowSpacingProperty(), winrt::box_value(value));
	}

	double StaggeredLayout::RowSpacing() const
	{
		return winrt::unbox_value<double>(GetValue(RowSpacingProperty()));
	}

	void StaggeredLayout::DesiredColumnWidth(double value)
	{
		SetValue(DesiredColumnWidthProperty(), winrt::box_value(value));
	}

	double StaggeredLayout::DesiredColumnWidth() const
	{
		return winrt::unbox_value<double>(GetValue(DesiredColumnWidthProperty()));
	}

	StaggeredLayoutItemsStretch StaggeredLayout::ItemsStretch() const
	{
		return winrt::unbox_value<StaggeredLayoutItemsStretch>(GetValue(ItemsStretchProperty()));
	}

	void StaggeredLayout::ItemsStretch(StaggeredLayoutItemsStretch value)
	{
		SetValue(ItemsStretchProperty(), winrt::box_value(value));
	}

	void StaggeredLayout::OnDependencyPropertyChanged(
		winrt::DependencyObject const& sender,
		winrt::DependencyPropertyChangedEventArgs const&)
	{
		if (auto d = sender.try_as<winrt::ILayoutProtected>())
			d.InvalidateMeasure();
	}

	int StaggeredLayout::GetColumnIndex(std::span<const double> columnHeights)
	{
		int columnIndex = 0;
		double height = columnHeights[0];
		for (int i = 1; i < static_cast<int>(columnHeights.size()); i++)
		{
			if (columnHeights[i] < height)
			{
				columnIndex = i;
				height = columnHeights[i];
			}
		}

		return columnIndex;
	}

	void StaggeredLayout::InitializeForContextCore(winrt::VirtualizingLayoutContext const& context)
	{
		auto state = context.LayoutState();
		winrt::com_ptr<StaggeredLayoutState> stackState = nullptr;
		if (state)
		{
			stackState = GetAsStackState(state);
		}

		if (!stackState)
		{
			assert(state == NULL);

			// Custom deriving layouts could potentially be stateful.
			// If that is the case, we will just create the base state required by UniformGridLayout ourselves.
			stackState = winrt::make_self<StaggeredLayoutState>();
			stackState->InitializeForContext(context);
			context.LayoutState(*stackState);
		}
	}

	void StaggeredLayout::UninitializeForContextCore(winrt::VirtualizingLayoutContext const& context)
	{
		context.LayoutState(nullptr);
	}

	Windows::Foundation::Size StaggeredLayout::MeasureOverride(
		winrt::VirtualizingLayoutContext const& context,
		winrt::Size const& availableSize)
	{
		const auto itemCount = context.ItemCount();
		if (itemCount == 0)
		{
			return winrt::Size(availableSize.Width, 0);
		}

		const auto realizationRect = context.RealizationRect();
		if ((realizationRect.Width == 0) && (realizationRect.Height == 0))
		{
			return winrt::Size(availableSize.Width, 0.0f);
		}

		const auto state = GetAsStackState(context.LayoutState());
		const auto desiredColumnWidth = DesiredColumnWidth();
		const auto columnSpacing = ColumnSpacing();
		const auto rowSpacing = RowSpacing();

		float availableWidth = availableSize.Width;
		float availableHeight = availableSize.Height;

		double columnWidth;
		int numColumns;
		if (ItemsStretch() == StaggeredLayoutItemsStretch::None)
		{
			columnWidth = std::isnan(desiredColumnWidth) ? availableWidth : std::min<double>(desiredColumnWidth, availableWidth);
			numColumns = std::max(1, static_cast<int>(std::floor(availableWidth / (columnWidth + columnSpacing))));
		}
		else
		{
			if (std::isnan(desiredColumnWidth) || desiredColumnWidth > availableWidth)
			{
				columnWidth = availableWidth;
				numColumns = 1;
			}
			else
			{
				// 0.0001 is to prevent floating point errors
				auto tempAvailableWidth = availableWidth + columnSpacing - 0.0001;
				numColumns = static_cast<int>(std::floor(tempAvailableWidth / (desiredColumnWidth + columnSpacing)));
				columnWidth = tempAvailableWidth / numColumns - columnSpacing;
			}
		}

		if (std::abs(columnWidth - state->ColumnWidth()) > std::numeric_limits<double>::epsilon())
		{
			// The items will need to be remeasured
			state->Clear();
		}

		state->ColumnWidth(columnWidth);

		double totalWidth = columnWidth + ((numColumns - 1) * (columnWidth + columnSpacing));
		if (totalWidth > availableWidth)
		{
			numColumns--;
		}
		else if (std::isinf(availableWidth))
		{
			availableWidth = static_cast<float>(totalWidth);
		}

		if (numColumns != state->NumberOfColumns())
		{
			// The items will not need to be remeasured, but they will need to go into new columns
			state->ClearColumns();
		}

		if (std::abs(rowSpacing - state->RowSpacing()) > std::numeric_limits<double>::epsilon())
		{
			// If the RowSpacing changes the height of the rows will be different.
			// The columns stores the height so we'll want to clear them out to
			// get the proper height
			state->ClearColumns();
			state->RowSpacing(rowSpacing);
		}

		auto columnHeights = std::make_unique<double[]>(numColumns);
		auto itemsPerColumn = std::make_unique<int[]>(numColumns);
		std::unordered_set<int> deadColumns;

		for (int i = 0; i < itemCount; i++)
		{
			int columnIndex = GetColumnIndex({ columnHeights.get(), static_cast<size_t>(numColumns) });

			bool measured = false;
			StaggeredItem* item = state->GetItemAt(i);
			winrt::UIElement itemElement = item->Element();
			if (item->Height() == 0)
			{
				// Item has not been measured yet. Get the element and store the values
				itemElement = context.GetOrCreateElementAt(i);
				item->Element(itemElement);
				itemElement.Measure(Windows::Foundation::Size(static_cast<float>(columnWidth), static_cast<float>(availableHeight)));
				item->Height(itemElement.DesiredSize().Height);
				measured = true;
			}

			double spacing = itemsPerColumn[columnIndex] > 0 ? rowSpacing : 0;
			const auto top = columnHeights[columnIndex] + spacing;
			item->Top(top);
			double bottom = top + item->Height();
			columnHeights[columnIndex] = bottom;
			itemsPerColumn[columnIndex]++;
			state->AddItemToColumn(item, columnIndex);

			if (bottom < winrt::RectHelper::GetTop(realizationRect))
			{
				// The bottom of the element is above the realization area
				if (itemElement)
				{
					context.RecycleElement(itemElement);
					item->Element(nullptr);
				}
			}
			else if (top > winrt::RectHelper::GetBottom(realizationRect))
			{
				// The top of the element is below the realization area
				if (itemElement)
				{
					context.RecycleElement(itemElement);
					item->Element(nullptr);
				}

				deadColumns.insert(columnIndex);
			}
			else if (!measured)
			{
				// We ALWAYS want to measure an item that will be in the bounds
				itemElement = context.GetOrCreateElementAt(i);
				item->Element(itemElement);
				itemElement.Measure(winrt::Size(static_cast<float>(columnWidth), static_cast<float>(availableHeight)));
				const auto elementHeight = itemElement.DesiredSize().Height;
				if (item->Height() != elementHeight)
				{
					// this item changed size; we need to recalculate layout for everything after this
					state->RemoveFromIndex(i + 1);
					item->Height(elementHeight);
					columnHeights[columnIndex] = top + elementHeight;
				}
			}

			if (static_cast<int>(deadColumns.size()) == numColumns)
			{
				break;
			}
		}

		auto desiredHeight = static_cast<float>(state->GetHeight());

		return { availableWidth, desiredHeight };
	}

	winrt::Size StaggeredLayout::ArrangeOverride(winrt::VirtualizingLayoutContext const& context, winrt::Size const& finalSize)
	{
		const auto realizationRect = context.RealizationRect();
		if ((realizationRect.Width == 0) && (realizationRect.Height == 0))
		{
			return finalSize;
		}

		auto state = GetAsStackState(context.LayoutState());
		const auto numberOfColumns = state->NumberOfColumns();
		const auto columnWidth = state->ColumnWidth();
		const auto columnSpacing = ColumnSpacing();

		for (int columnIndex = 0; columnIndex < numberOfColumns; columnIndex++)
		{
			const auto& layout = state->GetColumnLayout(columnIndex);
			for (size_t i = 0; i < layout.size(); i++)
			{
				const StaggeredItem* item = layout[i];
				const auto itemTop = item->Top();
				const auto itemHeight = item->Height();
				double bottom = itemTop + itemHeight;
				if (bottom < winrt::RectHelper::GetTop(realizationRect))
				{
					// element is above the realization bounds
					continue;
				}

				if (itemTop <= winrt::RectHelper::GetBottom(realizationRect))
				{
					double itemHorizontalOffset = (columnWidth * columnIndex) + (columnSpacing * columnIndex);

					winrt::Rect bounds = winrt::Rect(
						static_cast<float>(itemHorizontalOffset),
						static_cast<float>(itemTop),
						static_cast<float>(columnWidth),
						static_cast<float>(itemHeight));
					winrt::UIElement element = context.GetOrCreateElementAt(item->Index());
					element.Arrange(bounds);
				}
				else
				{
					break;
				}
			}
		}

		return finalSize;
	}

	void StaggeredLayout::OnItemsChangedCore(
		winrt::VirtualizingLayoutContext const& context,
		winrt::IInspectable const&,
		winrt::NotifyCollectionChangedEventArgs const& args)
	{
		const auto state = GetAsStackState(context.LayoutState());
		switch (args.Action())
		{
		case winrt::NotifyCollectionChangedAction::Add:
			state->RemoveFromIndex(args.NewStartingIndex());
			break;
		case winrt::NotifyCollectionChangedAction::Replace:
		{
			const auto newStartingIndex = args.NewStartingIndex();
			state->RemoveFromIndex(newStartingIndex);
			state->RecycleElementAt(newStartingIndex);
			break;
		}
		case winrt::NotifyCollectionChangedAction::Move:
		{
			const auto newStartingIndex = args.NewStartingIndex();
			const auto oldStartingIndex = args.OldStartingIndex();
			int minIndex = std::min(newStartingIndex, oldStartingIndex);
			int maxIndex = std::max(newStartingIndex, oldStartingIndex);
			state->RemoveRange(minIndex, maxIndex);
		}
		break;
		case winrt::NotifyCollectionChangedAction::Remove:
			state->RemoveFromIndex(args.OldStartingIndex());
			break;
		case winrt::NotifyCollectionChangedAction::Reset:
			state->Clear();
			break;
		}
	}
}
