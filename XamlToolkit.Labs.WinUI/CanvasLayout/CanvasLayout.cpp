#include "pch.h"
#include "winrt_module_imports.h"
#ifdef __INTELLISENSE__
#include <algorithm>
#endif
#include "CanvasLayout.h"
#if __has_include("CanvasLayout.g.cpp")
#include "CanvasLayout.g.cpp"
#endif

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	winrt::Size CanvasLayout::MeasureOverride(winrt::VirtualizingLayoutContext const& context, [[maybe_unused]] winrt::Size availableSize)
	{
        int maxWidth = 0;
        int maxHeight = 0;

        // Get underlying data about positioning of items and determine if in viewport.
		auto realizationRect = context.RealizationRect();
        for (int i = 0; i < context.ItemCount(); i++)
        {
            if (auto item = context.GetItemAt(i).try_as<ICanvasLayoutItem>())
            {
                const auto left = item.Left();
                const auto top = item.Top();
                const auto width = item.Width();
                const auto height = item.Height();

                // See if this item pushes our maximum boundary
                maxWidth = std::max<int>(left + width, maxWidth);
                maxHeight = std::max<int>(top + height, maxHeight);

                // Calculate if this item is in our current viewport
                float itemLeft = static_cast<float>(left);
                float itemTop = static_cast<float>(top);
                float itemWidth = static_cast<float>(width);
                float itemHeight = static_cast<float>(height);

                winrt::Rect rect(itemLeft, itemTop, itemWidth, itemHeight);
                rect = winrt::RectHelper::Intersect(rect, realizationRect);

                // Check if we're in view now so we can compare to if we were last time.
                bool nowInView = rect.Width > 0 || rect.Height > 0;

                // If it wasn't visible and now is, realize the container
                const auto wasInView = item.IsInView();
                if (nowInView && !wasInView)
                {
                    auto element = context.GetOrCreateElementAt(i);
                    element.Measure(winrt::Size(itemWidth, itemHeight));
                }
                // If it was visible, but now isn't recycle the container
                else if (!nowInView && wasInView)
                {
                    auto element = context.GetOrCreateElementAt(i);
                    context.RecycleElement(element);
                }

                // Update our current visibility
                item.IsInView(nowInView);
            }
        }

        return winrt::Size(static_cast<float>(maxWidth), static_cast<float>(maxHeight));
	}

	winrt::Size CanvasLayout::ArrangeOverride(winrt::VirtualizingLayoutContext const& context, winrt::Size finalSize)
	{
        for (int i = 0; i < context.ItemCount(); i++)
        {
            if (auto item = context.GetItemAt(i).try_as<ICanvasLayoutItem>(); item && item.IsInView())
            {
                auto container = context.GetOrCreateElementAt(i);
                // Is it better to have cached this from above?
                float itemLeft = static_cast<float>(item.Left());
                float itemTop = static_cast<float>(item.Top());
                float itemWidth = static_cast<float>(item.Width());
                float itemHeight = static_cast<float>(item.Height());
                container.Arrange(winrt::Rect(itemLeft, itemTop, itemWidth, itemHeight));
            }
        }

        return finalSize;
	}
}
