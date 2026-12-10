#include "pch.h"
#include "winrt_module_imports.h"
#ifdef __INTELLISENSE__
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

		double dragLength = DragLength();
		if (dragLength <= 0.0)
		{
			ResetPointerManipulation();
			return;
		}

		double position = GetPointerAxisPosition(e);
		double percent = IsHorizontal() ? (position / dragLength) : (1.0 - position / dragLength);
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

		double dragLength = DragLength();
		if (dragLength > 0.0)
		{
			double position = GetPointerAxisPosition(e);
			position = std::clamp(std::max<double>(0.0, position), 0.0, dragLength);
			double percent = IsHorizontal() ? (position / dragLength) : (1.0 - position / dragLength);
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
			_containerCanvas.ReleasePointerCapture(e.Pointer());
			_isCanvasPointerCaptured = false;
		}

		DetachToolTip();
	}

	void RangeSelector::ContainerCanvas_PointerMoved([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		double position = GetPointerAxisPosition(e);

		if (_pointerManipulatingMin)
		{
			RangeStart(DragThumb(_minThumb, 0, DragLength(), position));
			if (_toolTip)
			{
				UpdateToolTip(_minThumb, RangeStart());
			}
		}
		else if (_pointerManipulatingMax)
		{
			RangeEnd(DragThumb(_maxThumb, 0, DragLength(), position));
			if (_toolTip)
			{
				UpdateToolTip(_maxThumb, RangeEnd());
			}
		}
	}

	void RangeSelector::ContainerCanvas_PointerPressed([[maybe_unused]] winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e)
	{
		if (!e.GetCurrentPoint(_containerCanvas).Properties().IsLeftButtonPressed())
		{
			return;
		}

		double dragLength = DragLength();
		if (dragLength <= 0.0)
		{
			return;
		}

		e.Handled(true);

		_pointerManipulatingMin = false;
		_pointerManipulatingMax = false;

		_isCanvasPointerCaptured = _containerCanvas.CapturePointer(e.Pointer());

		double position = GetPointerAxisPosition(e);
		position = std::clamp(std::max<double>(0.0, position), 0.0, dragLength);
		double percent = IsHorizontal() ? (position / dragLength) : (1.0 - position / dragLength);
		double normalizedPosition = Minimum() + percent * (Maximum() - Minimum());

		double upperValueDiff = std::abs(RangeEnd() - normalizedPosition);
		double lowerValueDiff = std::abs(RangeStart() - normalizedPosition);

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
		const bool needsReset = _pointerManipulatingMin || _pointerManipulatingMax || (_toolTip && _toolTip.IsOpen());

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

		const bool toolTipOpen = _toolTip && _toolTip.IsOpen();
		if (!_pointerManipulatingMin && !_pointerManipulatingMax && !toolTipOpen)
		{
			return;
		}

		ResetPointerManipulation();
	}
}
