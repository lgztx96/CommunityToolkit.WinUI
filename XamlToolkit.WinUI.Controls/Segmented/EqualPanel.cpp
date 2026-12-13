#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#include <ranges>
#endif
#include "EqualPanel.h"
#if __has_include("EqualPanel.g.cpp")
#include "EqualPanel.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	const wil::single_threaded_property<winrt::DependencyProperty> EqualPanel::OrientationProperty =
		winrt::DependencyProperty::Register(
			L"Orientation",
			winrt::xaml_typename<winrt::Orientation>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata{
				winrt::box_value(winrt::Orientation::Horizontal),
				&EqualPanel::OnEqualPanelPropertyChanged });

	winrt::Orientation EqualPanel::Orientation() const
	{
		return winrt::unbox_value<winrt::Orientation>(GetValue(OrientationProperty()));
	}

	void EqualPanel::Orientation(winrt::Orientation const& value) const
	{
		SetValue(OrientationProperty(), winrt::box_value(value));
	}

	const wil::single_threaded_property<winrt::DependencyProperty> EqualPanel::SpacingProperty =
		winrt::DependencyProperty::Register(
			L"Spacing",
			winrt::xaml_typename<double>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(winrt::box_value(0.0), &EqualPanel::OnEqualPanelPropertyChanged));

	double EqualPanel::Spacing() const
	{
		return winrt::unbox_value<double>(GetValue(SpacingProperty()));
	}

	void EqualPanel::Spacing(double value)
	{
		return SetValue(SpacingProperty(), winrt::box_value(value));
	}

	EqualPanel::EqualPanel()
	{
		RegisterPropertyChangedCallback(winrt::FrameworkElement::HorizontalAlignmentProperty(), &EqualPanel::OnAlignmentChanged);
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	EqualPanel::~EqualPanel()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::Size EqualPanel::MeasureOverride(winrt::Size availableSize)
	{
		_maxItemWidth = 0;
		_maxItemHeight = 0;

		auto children = wil::to_vector(Children());
		auto elements = children | std::ranges::views::filter([](auto&& e)
		{ return e.Visibility() == winrt::Visibility::Visible; });
		_visibleItemsCount = 0;

		for (const auto& child : elements)
		{
			child.Measure(availableSize);
			const auto desiredSize = child.DesiredSize();
			_maxItemWidth = std::max<double>(_maxItemWidth, desiredSize.Width);
			_maxItemHeight = std::max<double>(_maxItemHeight, desiredSize.Height);
			_visibleItemsCount++;
		}

		// No children, no space taken
		if (_visibleItemsCount == 0)
			return winrt::Size(0, 0);

		// Determine if the desired alignment is stretched.
		// Don't stretch if infinite space is available though. Attempting to divide infinite space will result in a crash.
		bool stretch = false;
		switch (Orientation())
		{
		case winrt::Orientation::Horizontal:
			stretch =
				(HorizontalAlignment() == winrt::HorizontalAlignment::Stretch) &&
				!std::isinf(availableSize.Width);
			break;

		case winrt::Orientation::Vertical:
		default:
			stretch =
				(VerticalAlignment() == winrt::VerticalAlignment::Stretch) &&
				!std::isinf(availableSize.Height);
			break;
		}

		// Define UV coords for orientation agnostic XY manipulation
		auto uvSize = UVCoord(0.0, 0.0, Orientation());
		auto maxItemSize = UVCoord(_maxItemWidth, _maxItemHeight, Orientation());
		double availableU = Orientation() == winrt::Orientation::Horizontal ? availableSize.Width : availableSize.Height;

		if (stretch)
		{
			// Adjust maxItemU to form equal rows/columns by available U space (adjust for spacing)
			double totalU = availableU - (Spacing() * (_visibleItemsCount - 1));
			maxItemSize.U(totalU / _visibleItemsCount);

			// Set uSize/vSize for XY result construction
			uvSize.U(availableU);
			uvSize.V(maxItemSize.V());
		}
		else
		{
			uvSize.U((maxItemSize.U() * _visibleItemsCount) + (Spacing() * (_visibleItemsCount - 1)));
			uvSize.V(maxItemSize.V());
		}

		return winrt::Size(static_cast<float>(uvSize.X), static_cast<float>(uvSize.Y));
	}

	winrt::Size EqualPanel::ArrangeOverride(winrt::Size finalSize)
	{
		// Define UV axis
		auto orientation = Orientation();
		auto spacing = Spacing();
		auto pos = UVCoord(0, 0, orientation);
		double* maxItemU = &_maxItemWidth;
		double finalSizeU = finalSize.Width;
		if (orientation == winrt::Orientation::Vertical)
		{
			maxItemU = &_maxItemHeight;
			finalSizeU = finalSize.Height;
		}

		// Check if there's more (little) width available - if so, set max item width to the maximum possible as we have an almost perfect height.
		if (finalSizeU > _visibleItemsCount * *maxItemU + (spacing * (_visibleItemsCount - 1)))
		{
			*maxItemU = (finalSizeU - (spacing * (_visibleItemsCount - 1))) / _visibleItemsCount;
		}

		if (finalSize.Width > _visibleItemsCount * _maxItemWidth + (spacing * (_visibleItemsCount - 1)))
		{
			_maxItemWidth = (finalSize.Width - (spacing * (_visibleItemsCount - 1))) / _visibleItemsCount;
		}

		auto children = wil::to_vector(Children());
		auto elements = children | std::ranges::views::filter([](auto&& e)
		{ return e.Visibility() == winrt::Visibility::Visible; });
		for (const auto& child : elements)
		{
			child.Arrange(winrt::Rect(
				static_cast<float>(pos.X),
				static_cast<float>(pos.Y),
				static_cast<float>(_maxItemWidth),
				static_cast<float>(_maxItemHeight)));

			pos.U(pos.U() + *maxItemU + spacing);
		}

		return finalSize;
	}

	void EqualPanel::OnAlignmentChanged(winrt::DependencyObject const& sender, [[maybe_unused]] winrt::DependencyProperty const& dp)
	{
		if (auto panel = sender.try_as<winrt::UIElement>())
		{
			panel.InvalidateMeasure();
		}
	}

	void EqualPanel::OnEqualPanelPropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (auto panel = d.try_as<winrt::UIElement>())
		{
			panel.InvalidateMeasure();
		}
	}
}
