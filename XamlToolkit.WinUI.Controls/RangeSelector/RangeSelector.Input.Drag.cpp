#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#endif
#include "RangeSelector.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void RangeSelector::MinThumb_DragDelta([[maybe_unused]] winrt::IInspectable const& sender, winrt::DragDeltaEventArgs const& e)
	{
		double delta = _isHorizontal ? e.HorizontalChange() : e.VerticalChange();

		_absolutePosition += delta;

		const double trackLength = TrackLength();
		const bool valueChanged = UpdateMinRangeFromPosition(_absolutePosition, trackLength);

		if (_toolTip)
		{
			UpdateToolTip(_minThumb, RangeStart(), valueChanged);
		}
	}

	void RangeSelector::MaxThumb_DragDelta([[maybe_unused]] winrt::IInspectable const& sender, winrt::DragDeltaEventArgs const& e)
	{
		double delta = _isHorizontal ? e.HorizontalChange() : e.VerticalChange();

		_absolutePosition += delta;

		const double trackLength = TrackLength();
		const bool valueChanged = UpdateMaxRangeFromPosition(_absolutePosition, trackLength);

		if (_toolTip)
		{
			UpdateToolTip(_maxThumb, RangeEnd(), valueChanged);
		}
	}

	void RangeSelector::MinThumb_DragStarted([[maybe_unused]] winrt::IInspectable const& sender, winrt::DragStartedEventArgs const& e)
	{
		_pointerManipulatingMin = false;
		_pointerManipulatingMax = false;

		OnThumbDragStarted(e);
		if (_minThumb)
		{
			Thumb_DragStarted(_minThumb);
		}
	}

	void RangeSelector::MaxThumb_DragStarted([[maybe_unused]] winrt::IInspectable const& sender, winrt::DragStartedEventArgs const& e)
	{
		_pointerManipulatingMin = false;
		_pointerManipulatingMax = false;

		OnThumbDragStarted(e);
		if (_maxThumb)
		{
			Thumb_DragStarted(_maxThumb);
		}
	}

	void RangeSelector::Thumb_DragCompleted(winrt::IInspectable const& sender, winrt::DragCompletedEventArgs const& e)
	{
		OnThumbDragCompleted(e);

		auto args = sender == _minThumb
						? winrt::make_self<RangeChangedEventArgs>(_oldValue, RangeStart(), RangeSelectorProperty::MinimumValue)
						: winrt::make_self<RangeChangedEventArgs>(_oldValue, RangeEnd(), RangeSelectorProperty::MaximumValue);

		OnValueChanged(*args);

		_pointerManipulatingMin = false;
		_pointerManipulatingMax = false;

		SyncThumbs();

		if (_toolTip)
		{
			DetachToolTip();
		}

		winrt::VisualStateManager::GoToState(*this, NormalState, true);
	}

	double RangeSelector::TrackLength() const
	{
		if (_isHorizontal)
		{
			return std::max(0.0, _containerCanvas.get().ActualWidth() - _minThumb.get().ActualWidth());
		}
		else
		{
			return std::max(0.0, _containerCanvas.get().ActualHeight() - _minThumb.get().ActualHeight());
		}
	}

	double RangeSelector::DragThumb(winrt::Thumb const& thumb, double min, double max, double nextPos, double trackLength)
	{
		if (trackLength <= 0.0)
		{
			return thumb == _minThumb ? RangeStart() : RangeEnd();
		}

		nextPos = std::max<double>(min, nextPos);
		nextPos = std::min<double>(max, nextPos);

		if (_isHorizontal)
		{
			winrt::Canvas::SetLeft(thumb, nextPos);
		}
		else
		{
			winrt::Canvas::SetTop(thumb, nextPos);
		}

		double percent = _isHorizontal ? (nextPos / trackLength) : (1.0 - nextPos / trackLength);

		return Minimum() + percent * (Maximum() - Minimum());
	}

	bool RangeSelector::UpdateMinRangeFromPosition(double position, double trackLength)
	{
		if (trackLength <= 0.0)
		{
			return false;
		}

		const double newValue = MoveToStepFrequency(DragThumb(_minThumb, 0, trackLength, position, trackLength));
		if (newValue != RangeStart())
		{
			RangeStart(newValue);
			return true;
		}

		SyncActiveRectangle();
		return false;
	}

	bool RangeSelector::UpdateMaxRangeFromPosition(double position, double trackLength)
	{
		if (trackLength <= 0.0)
		{
			return false;
		}

		const double newValue = MoveToStepFrequency(DragThumb(_maxThumb, 0, trackLength, position, trackLength));
		if (newValue != RangeEnd())
		{
			RangeEnd(newValue);
			return true;
		}

		SyncActiveRectangle();
		return false;
	}

	void RangeSelector::Thumb_DragStarted(winrt::Thumb const& thumb)
	{
		const auto useMin = (thumb == _minThumb);
		const auto& otherThumb = useMin ? _maxThumb : _minThumb;

		_absolutePosition = _isHorizontal ? winrt::Canvas::GetLeft(thumb) : winrt::Canvas::GetTop(thumb);

		winrt::Canvas::SetZIndex(thumb, 10);
		winrt::Canvas::SetZIndex(otherThumb, 0);

		_oldValue = useMin ? RangeStart() : RangeEnd();

		if (_toolTip)
		{
			AttachToolTip(thumb);
			UpdateToolTip(thumb, _oldValue, true);
		}

		winrt::VisualStateManager::GoToState(*this, useMin ? MinPressedState : MaxPressedState, true);
	}
}
