#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#endif
#include "RangeSelector.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void RangeSelector::ContainerCanvas_PointerEntered([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e)
	{
		winrt::VisualStateManager::GoToState(*this, PointerOverState, false);
	}

	void RangeSelector::ContainerCanvas_PointerExited([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		if (_isCanvasPointerCaptured)
		{
			return;
		}

		if (!_pointerManipulatingMin && !_pointerManipulatingMax)
		{
			winrt::VisualStateManager::GoToState(*this, NormalState, false);
			return;
		}

		double trackLength = TrackLength();
		if (trackLength <= 0.0)
		{
			ResetPointerManipulation();
			return;
		}

		double position = GetPointerAxisPosition(e);
		double percent = _isHorizontal ? (position / trackLength) : (1.0 - position / trackLength);
		double normalizedPosition = Minimum() + percent * (Maximum() - Minimum());

		if (_pointerManipulatingMin)
		{
			_pointerManipulatingMin = false;
			auto args = winrt::make_self<RangeChangedEventArgs>(RangeStart(), normalizedPosition, RangeSelectorProperty::MinimumValue);
			OnValueChanged(*args);
		}
		else if (_pointerManipulatingMax)
		{
			_pointerManipulatingMax = false;
			auto args = winrt::make_self<RangeChangedEventArgs>(RangeEnd(), normalizedPosition, RangeSelectorProperty::MaximumValue);
			OnValueChanged(*args);
		}

		ResetPointerManipulation();
	}

	void RangeSelector::ContainerCanvas_PointerReleased([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		const bool wasManipulatingMin = std::exchange(_pointerManipulatingMin, false);
		const bool wasManipulatingMax = std::exchange(_pointerManipulatingMax, false);

		double trackLength = TrackLength();
		if (trackLength > 0.0)
		{
			double position = GetPointerAxisPosition(e);
			position = std::clamp(std::max<double>(0.0, position), 0.0, trackLength);
			double percent = _isHorizontal ? (position / trackLength) : (1.0 - position / trackLength);
			double normalizedPosition = Minimum() + percent * (Maximum() - Minimum());

			if (wasManipulatingMin)
			{
				auto args = winrt::make_self<RangeChangedEventArgs>(RangeStart(), normalizedPosition, RangeSelectorProperty::MinimumValue);
				OnValueChanged(*args);
			}
			else if (wasManipulatingMax)
			{
				auto args = winrt::make_self<RangeChangedEventArgs>(RangeEnd(), normalizedPosition, RangeSelectorProperty::MaximumValue);
				OnValueChanged(*args);
			}
		}

		SyncThumbs();

		if (_containerCanvas && _isCanvasPointerCaptured)
		{
			_containerCanvas.get().ReleasePointerCapture(e.Pointer());
			_isCanvasPointerCaptured = false;
		}

		DetachToolTip();
	}

	void RangeSelector::ContainerCanvas_PointerMoved([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		double position = GetPointerAxisPosition(e);

		if (_pointerManipulatingMin)
		{
			const double trackLength = TrackLength();
			const bool valueChanged = UpdateMinRangeFromPosition(position, trackLength);
			if (_toolTip)
			{
				UpdateToolTip(_minThumb, RangeStart(), valueChanged);
			}
		}
		else if (_pointerManipulatingMax)
		{
			const double trackLength = TrackLength();
			const bool valueChanged = UpdateMaxRangeFromPosition(position, trackLength);
			if (_toolTip)
			{
				UpdateToolTip(_maxThumb, RangeEnd(), valueChanged);
			}
		}
	}

	void RangeSelector::ContainerCanvas_PointerPressed([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		if (!e.GetCurrentPoint(_containerCanvas).Properties().IsLeftButtonPressed())
		{
			return;
		}

		double trackLength = TrackLength();
		if (trackLength <= 0.0)
		{
			return;
		}

		e.Handled(true);

		_pointerManipulatingMin = false;
		_pointerManipulatingMax = false;

		_isCanvasPointerCaptured = _containerCanvas.get().CapturePointer(e.Pointer());

		double position = GetPointerAxisPosition(e);
		position = std::clamp(std::max<double>(0.0, position), 0.0, trackLength);
		double percent = _isHorizontal ? (position / trackLength) : (1.0 - position / trackLength);
		const double minimum = Minimum();
		const double maximum = Maximum();
		double normalizedPosition = minimum + percent * (maximum - minimum);

		const double rangeStart = RangeStart();
		const double rangeEnd = RangeEnd();
		double upperValueDiff = std::abs(rangeEnd - normalizedPosition);
		double lowerValueDiff = std::abs(rangeStart - normalizedPosition);

		if (upperValueDiff < lowerValueDiff)
		{
			RangeEnd(normalizedPosition);
			_pointerManipulatingMax = true;
			if (_maxThumb)
			{
				Thumb_DragStarted(_maxThumb);
			}
		}
		else
		{
			RangeStart(normalizedPosition);
			_pointerManipulatingMin = true;
			if (_minThumb)
			{
				Thumb_DragStarted(_minThumb);
			}
		}

		SyncThumbs();
	}

	void RangeSelector::ContainerCanvas_PointerCaptureLost([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e)
	{
		const bool needsReset = _pointerManipulatingMin || _pointerManipulatingMax || (_toolTip && _toolTip.get().IsOpen());

		_isCanvasPointerCaptured = false;

		if (needsReset)
		{
			ResetPointerManipulation();
		}
	}

	void RangeSelector::Thumb_PointerCaptureLost([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e)
	{
		auto thumb = sender.as<winrt::Thumb>();
		if (thumb != _minThumb && thumb != _maxThumb)
		{
			return;
		}

		const bool toolTipOpen = _toolTip && _toolTip.get().IsOpen();
		if (!_pointerManipulatingMin && !_pointerManipulatingMax && !toolTipOpen)
		{
			return;
		}

		ResetPointerManipulation();
	}
}
