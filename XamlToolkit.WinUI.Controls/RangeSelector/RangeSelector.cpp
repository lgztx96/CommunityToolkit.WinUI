#include "pch.h"
#include "winrt_module_imports.h"
#ifdef __INTELLISENSE__
#include <algorithm>
#include <cmath>
#include <limits>
#endif
#include "RangeSelector.h"
#if __has_include("RangeSelector.g.cpp")
#include "RangeSelector.g.cpp"
#endif
#include "../Diagnostics/ToolkitProfilerTracing.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::MinimumProperty =
        winrt::DependencyProperty::Register(
            L"Minimum",
            winrt::xaml_typename<double>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata{ winrt::box_value(DefaultMinimum), &RangeSelector::MinimumChangedCallback });

    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::MaximumProperty =
        winrt::DependencyProperty::Register(
            L"Maximum",
            winrt::xaml_typename<double>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata{ winrt::box_value(DefaultMaximum), &RangeSelector::MaximumChangedCallback });

    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::RangeStartProperty =
        winrt::DependencyProperty::Register(
            L"RangeStart",
            winrt::xaml_typename<double>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata{ winrt::box_value(DefaultMinimum), &RangeSelector::RangeMinChangedCallback });

    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::RangeEndProperty =
        winrt::DependencyProperty::Register(
            L"RangeEnd",
            winrt::xaml_typename<double>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata{ winrt::box_value(DefaultMaximum), &RangeSelector::RangeMaxChangedCallback });

    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::StepFrequencyProperty =
        winrt::DependencyProperty::Register(
            L"StepFrequency",
            winrt::xaml_typename<double>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata{ winrt::box_value(DefaultStepFrequency) });

    const wil::single_threaded_property<winrt::DependencyProperty> RangeSelector::OrientationProperty =
        winrt::DependencyProperty::Register(
            L"Orientation",
            winrt::xaml_typename<winrt::Orientation>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata
            {
                winrt::box_value(winrt::Orientation::Horizontal),
                &RangeSelector::OrientationChangedCallback
            });

    RangeSelector::RangeSelector()
    {
        DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
        XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
    }

    RangeSelector::~RangeSelector()
    {
    	XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
    }

    void RangeSelector::OnApplyTemplate()
    {
        if (_minThumb)
        {
			_minThumb.DragCompleted(_minThumbDragCompletedToken);
			_minThumb.DragDelta(_minThumbDragDeltaToken);
			_minThumb.DragStarted(_minThumbDragStartedToken);
			_minThumb.KeyUp(_minThumbKeyUpToken);
			_minThumb.KeyDown(_minThumbKeyDownToken);
        }

        if (_maxThumb)
        {
			_maxThumb.DragCompleted(_maxThumbDragCompletedToken);
			_maxThumb.DragDelta(_maxThumbDragDeltaToken);
			_maxThumb.DragStarted(_maxThumbDragStartedToken);
			_maxThumb.KeyUp(_maxThumbKeyUpToken);
			_maxThumb.KeyDown(_maxThumbKeyDownToken);
        }

        if (_containerCanvas)
        {
			_containerCanvas.SizeChanged(_canvasSizeChangedToken);
            _containerCanvas.PointerPressed(_canvasPointerPressedToken);
			_containerCanvas.PointerMoved(_canvasPointerMovedToken);
			_containerCanvas.PointerReleased(_canvasPointerReleasedToken);
			_containerCanvas.PointerExited(_canvasPointerExitedToken);
        }

        // Need to make sure the values can be set in XAML and don't overwrite each other
        VerifyValues();
        _valuesAssigned = true;

        _activeRectangle = GetTemplateChild(ActiveRectanglePartName).try_as<winrt::Rectangle>();
        _minThumb = GetTemplateChild(MinThumbPartName).try_as<winrt::Thumb>();
        _maxThumb = GetTemplateChild(MaxThumbPartName).try_as<winrt::Thumb>();
        _containerCanvas = GetTemplateChild(ContainerCanvasPartName).try_as<winrt::Canvas>();

        if (_minThumb)
        {
            _minThumbDragCompletedToken = _minThumb.DragCompleted({ this, &RangeSelector::Thumb_DragCompleted });
            _minThumbDragDeltaToken = _minThumb.DragDelta({ this, &RangeSelector::MinThumb_DragDelta });
            _minThumbDragStartedToken = _minThumb.DragStarted({ this, &RangeSelector::MinThumb_DragStarted });
            _minThumbKeyDownToken = _minThumb.KeyDown({ this, &RangeSelector::MinThumb_KeyDown });
            _minThumbKeyUpToken = _minThumb.KeyUp({ this, &RangeSelector::Thumb_KeyUp });
        }

        if (_maxThumb)
        {
            _maxThumbDragCompletedToken = _maxThumb.DragCompleted({ this, &RangeSelector::Thumb_DragCompleted });
            _maxThumbDragDeltaToken = _maxThumb.DragDelta({ this, &RangeSelector::MaxThumb_DragDelta });
            _maxThumbDragStartedToken = _maxThumb.DragStarted({ this, &RangeSelector::MaxThumb_DragStarted });
            _maxThumbKeyDownToken = _maxThumb.KeyDown({ this, &RangeSelector::MaxThumb_KeyDown });
            _maxThumbKeyUpToken = _maxThumb.KeyUp({ this, &RangeSelector::Thumb_KeyUp });
        }

        if (_containerCanvas)
        {
            _canvasSizeChangedToken = _containerCanvas.SizeChanged({ this, &RangeSelector::ContainerCanvas_SizeChanged });
            _canvasPointerEnteredToken = _containerCanvas.PointerEntered({ this, &RangeSelector::ContainerCanvas_PointerEntered });
            _canvasPointerPressedToken = _containerCanvas.PointerPressed({ this, &RangeSelector::ContainerCanvas_PointerPressed });
            _canvasPointerMovedToken = _containerCanvas.PointerMoved({ this, &RangeSelector::ContainerCanvas_PointerMoved });
            _canvasPointerReleasedToken = _containerCanvas.PointerReleased({ this, &RangeSelector::ContainerCanvas_PointerReleased });
            //_canvasPointerExitedToken = _containerCanvas.PointerExited({ this, &RangeSelector::ContainerCanvas_PointerExited });
        }

        winrt::VisualStateManager::GoToState(*this, IsEnabled() ? NormalState : DisabledState, false);

        winrt::VisualStateManager::GoToState(*this, IsHorizontal() ? HorizontalState : VerticalState, true);

        _isEnabledChangedToken = IsEnabledChanged({ this, &RangeSelector::RangeSelector_IsEnabledChanged });

        if (_toolTip == nullptr)
        {
            _toolTip = winrt::ToolTip();
            _toolTipText = winrt::TextBlock();
            _toolTip.Content(_toolTipText);
        }

        base_type::OnApplyTemplate();
    }

    void RangeSelector::ContainerCanvas_SizeChanged(
        [[maybe_unused]] winrt::IInspectable const& sender, 
        [[maybe_unused]] winrt::SizeChangedEventArgs const& e)
    {
        SyncThumbs();
    }

    void RangeSelector::VerifyValues() const
    {
        auto minimum = Minimum();
        auto maximum = Maximum();
        auto rangeStart = RangeStart();
        auto rangeEnd = RangeEnd();

        if (minimum > maximum)
        {
            Minimum(maximum);
            Maximum(maximum);
        }

        if (minimum == maximum)
        {
            // Do nothing
        }

        if (!_maxSet)
        {
            RangeEnd(maximum);
        }

        if (!_minSet)
        {
            RangeStart(minimum);
        }

        if (rangeStart < minimum)
        {
            RangeStart(minimum);
        }

        if (rangeEnd < minimum)
        {
            RangeEnd(minimum);
        }

        if (rangeStart > maximum)
        {
            RangeStart(maximum);
        }

        if (rangeEnd > maximum)
        {
            RangeEnd(maximum);
        }

        if (rangeEnd < rangeStart)
        {
            RangeStart(rangeEnd);
        }
    }

    void RangeSelector::RangeMinToStepFrequency()
    {
        RangeStart(MoveToStepFrequency(RangeStart()));
    }

    void RangeSelector::RangeMaxToStepFrequency()
    {
        RangeEnd(MoveToStepFrequency(RangeEnd()));
    }

    double RangeSelector::MoveToStepFrequency(double rangeValue) const
    {
        auto minimum = Minimum();
        auto maximum = Maximum();
        auto stepFrequency = StepFrequency();

        double newValue = minimum + ((static_cast<int>(std::round((rangeValue - minimum) / stepFrequency))) * stepFrequency);

        if (newValue < minimum)
        {
            return minimum;
        }
        else if (newValue > maximum || maximum - newValue < stepFrequency)
        {
            return maximum;
        }
        else
        {
            return newValue;
        }
    }

    void RangeSelector::SyncThumbs(bool fromMinKeyDown, bool fromMaxKeyDown)
    {
        if (_containerCanvas == nullptr)
        {
            return;
        }

        auto minimum = Minimum();
        auto maximum = Maximum();
        auto dragLength = DragLength();
        auto rangeStart = RangeStart();
        auto rangeEnd = RangeEnd();

        double relativeStart, relativeEnd;

        if (IsHorizontal())
        {
            relativeStart = ((rangeStart - minimum) / (maximum - minimum)) * dragLength;
            relativeEnd = ((rangeEnd - minimum) / (maximum - minimum)) * dragLength;
        }
        else
        {
            relativeStart = (1.0 - (rangeStart - minimum) / (maximum - minimum)) * dragLength;
            relativeEnd = (1.0 - (rangeEnd - minimum) / (maximum - minimum)) * dragLength;
        }

        if (IsHorizontal())
        {
            winrt::Canvas::SetLeft(_minThumb, relativeStart);
            winrt::Canvas::SetLeft(_maxThumb, relativeEnd);
        }
        else
        {
            winrt::Canvas::SetTop(_minThumb, relativeStart);
            winrt::Canvas::SetTop(_maxThumb, relativeEnd);
        }

        if (fromMinKeyDown || fromMaxKeyDown)
        {
            const auto& activeThumb = fromMinKeyDown ? _minThumb : _maxThumb;
            double initialPos = fromMinKeyDown ? relativeStart : relativeEnd;

            double otherPos = IsHorizontal()
                ? (fromMinKeyDown ? winrt::Canvas::GetLeft(_maxThumb) : winrt::Canvas::GetLeft(_minThumb))
                : (fromMinKeyDown ? winrt::Canvas::GetTop(_maxThumb) : winrt::Canvas::GetTop(_minThumb));

            double dragMin = fromMinKeyDown ? 0.0 : otherPos;
            double dragMax = fromMinKeyDown ? otherPos : dragLength;

            DragThumb(activeThumb, dragMin, dragMax, initialPos);
        }

        SyncActiveRectangle();
    }

    void RangeSelector::SyncActiveRectangle()
    {
        if (_containerCanvas == nullptr)
        {
            return;
        }

        if (_minThumb == nullptr)
        {
            return;
        }

        if (_maxThumb == nullptr)
        {
            return;
        }

        if (IsHorizontal())
        {
            auto minLeft = winrt::Canvas::GetLeft(_minThumb);
            auto maxLeft = winrt::Canvas::GetLeft(_maxThumb);

            winrt::Canvas::SetLeft(_activeRectangle, minLeft);
            winrt::Canvas::SetTop(_activeRectangle, (_containerCanvas.ActualHeight() - _activeRectangle.ActualHeight()) / 2);

            _activeRectangle.Width(std::max<double>(0.0, maxLeft - minLeft));
        }
        else {
            auto minTop = winrt::Canvas::GetTop(_minThumb);
            auto maxTop = winrt::Canvas::GetTop(_maxThumb);
            winrt::Canvas::SetTop(_activeRectangle, maxTop);
            winrt::Canvas::SetLeft(_activeRectangle, (_containerCanvas.ActualWidth() - _activeRectangle.ActualWidth()) / 2);
            _activeRectangle.Height(std::max<double>(0.0, minTop - maxTop));
        }
    }

    void RangeSelector::RangeSelector_IsEnabledChanged([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
    {
        winrt::VisualStateManager::GoToState(*this, IsEnabled() ? NormalState : DisabledState, true);
    }

    void RangeSelector::MinimumChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
    {
        auto control = d.try_as<class_type>();
        if (!control)
        {
            return;
        }

        auto rangeSelector = winrt::get_self<RangeSelector>(control);

        if (!rangeSelector->_valuesAssigned)
        {
            return;
        }

        auto newValue = winrt::unbox_value<double>(e.NewValue());
        auto oldValue = winrt::unbox_value<double>(e.OldValue());

        if (rangeSelector->Maximum() < newValue)
        {
            rangeSelector->Maximum(newValue + Epsilon);
        }

        if (rangeSelector->RangeStart() < newValue)
        {
            rangeSelector->RangeStart(newValue);
        }

        if (rangeSelector->RangeEnd() < newValue)
        {
            rangeSelector->RangeEnd(newValue);
        }

        if (newValue != oldValue)
        {
            rangeSelector->SyncThumbs();
        }
    }

    void RangeSelector::MaximumChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
    {
        auto control = d.try_as<class_type>();
        if (control == nullptr)
        {
            return;
        }

        auto rangeSelector = winrt::get_self<RangeSelector>(control);

        if (!rangeSelector->_valuesAssigned)
        {
            return;
        }

        auto newValue = winrt::unbox_value<double>(e.NewValue());
        auto oldValue = winrt::unbox_value<double>(e.OldValue());

        if (rangeSelector->Minimum() > newValue)
        {
            rangeSelector->Minimum(newValue - Epsilon);
        }

        if (rangeSelector->RangeEnd() > newValue)
        {
            rangeSelector->RangeEnd(newValue);
        }

        if (rangeSelector->RangeStart() > newValue)
        {
            rangeSelector->RangeStart(newValue);
        }

        if (newValue != oldValue)
        {
            rangeSelector->SyncThumbs();
        }
    }

    void RangeSelector::RangeMinChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
    {
        auto control = d.try_as<class_type>();
        if (control == nullptr)
        {
            return;
        }

        auto rangeSelector = winrt::get_self<RangeSelector>(control);

        rangeSelector->_minSet = true;

        if (!rangeSelector->_valuesAssigned)
        {
            return;
        }

        auto newValue = winrt::unbox_value<double>(e.NewValue());
        rangeSelector->RangeMinToStepFrequency();
        const auto minimum = rangeSelector->Minimum();
        const auto maximum = rangeSelector->Maximum();

        if (rangeSelector->_valuesAssigned)
        {
            if (newValue < minimum)
            {
                rangeSelector->RangeStart(minimum);
            }
            else if (newValue > maximum)
            {
                rangeSelector->RangeStart(maximum);
            }

            rangeSelector->SyncActiveRectangle();

            // If the new value is greater than the old max, move the max also
            if (newValue > rangeSelector->RangeEnd())
            {
                rangeSelector->RangeEnd(newValue);
            }
        }

        rangeSelector->SyncThumbs();
    }

    void RangeSelector::RangeMaxChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
    {
        auto control = d.try_as<class_type>();
        if (control == nullptr)
        {
            return;
        }

        auto rangeSelector = winrt::get_self<RangeSelector>(control);

        rangeSelector->_maxSet = true;

        if (!rangeSelector->_valuesAssigned)
        {
            return;
        }

        auto newValue = winrt::unbox_value<double>(e.NewValue());
        rangeSelector->RangeMaxToStepFrequency();
        const auto minimum = rangeSelector->Minimum();
        const auto maximum = rangeSelector->Maximum();

        if (rangeSelector->_valuesAssigned)
        {
            if (newValue < minimum)
            {
                rangeSelector->RangeEnd(minimum);
            }
            else if (newValue > maximum)
            {
                rangeSelector->RangeEnd(maximum);
            }

            rangeSelector->SyncActiveRectangle();

            // If the new max is less than the old minimum then move the minimum
            if (newValue < rangeSelector->RangeStart())
            {
                rangeSelector->RangeStart(newValue);
            }
        }

        rangeSelector->SyncThumbs();
    }

    void RangeSelector::OrientationChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
    {
        if (auto control = d.try_as<class_type>())
        {
            auto newValue = winrt::unbox_value<winrt::Orientation>(e.NewValue());
            auto oldValue = winrt::unbox_value<winrt::Orientation>(e.OldValue());

            auto rangeSelector = winrt::get_self<RangeSelector>(control);

            if (oldValue == winrt::Orientation::Horizontal && newValue == winrt::Orientation::Vertical)
            {
                if (rangeSelector->_minThumb)
                {
                    rangeSelector->_minThumb.ClearValue(Canvas::LeftProperty());
                }
                if (rangeSelector->_maxThumb)
                {
                    rangeSelector->_maxThumb.ClearValue(Canvas::LeftProperty());
                }
                if (rangeSelector->_activeRectangle)
                {
                    rangeSelector->_activeRectangle.ClearValue(Canvas::LeftProperty());
                    rangeSelector->_activeRectangle.ClearValue(FrameworkElement::HeightProperty());
                }
			}
			else if (oldValue == winrt::Orientation::Vertical && newValue == winrt::Orientation::Horizontal)
			{
				if (rangeSelector->_minThumb)
				{
					rangeSelector->_minThumb.ClearValue(Canvas::TopProperty());
				}
				if (rangeSelector->_maxThumb)
				{
					rangeSelector->_maxThumb.ClearValue(Canvas::TopProperty());
				}
				if (rangeSelector->_activeRectangle)
				{
					rangeSelector->_activeRectangle.ClearValue(Canvas::TopProperty());
                    rangeSelector->_activeRectangle.ClearValue(FrameworkElement::WidthProperty());
				}
			}

            bool isHorizontal = newValue == winrt::Orientation::Horizontal;

            winrt::VisualStateManager::GoToState(control, isHorizontal ? HorizontalState : VerticalState, false);

            rangeSelector->SyncThumbs();
        }
    }

    bool RangeSelector::IsHorizontal() const
    {
        return Orientation() == winrt::Orientation::Horizontal;
    }

    double RangeSelector::GetPointerAxisPosition(winrt::PointerRoutedEventArgs const& e) const
    {
        auto point = e.GetCurrentPoint(_containerCanvas).Position();
        return IsHorizontal() ? point.X : point.Y;
    }

    void RangeSelector::AttachToolTip(winrt::Thumb const& thumb)
    {
        if (_toolTip)
        {
            winrt::ToolTipService::SetToolTip(thumb, _toolTip);
            auto placement = IsHorizontal() ? winrt::PlacementMode::Top : winrt::PlacementMode::Left;
            winrt::ToolTipService::SetPlacement(thumb, placement);

            _toolTip.IsOpen(true);
        }
    }

    void RangeSelector::DetachToolTip(winrt::Thumb const& thumb)
    {
        if (_toolTip)
        {
            _toolTip.IsOpen(false);
            winrt::ToolTipService::SetToolTip(thumb, nullptr);
        }
    }

    void RangeSelector::UpdateToolTip(winrt::Thumb const& thumb, double newValue)
    {
        _toolTipText.Text(winrt::format(L"{:.2f}", newValue));

        _toolTip.Measure(winrt::Windows::Foundation::Size{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() });
        auto desiredSize = _toolTip.DesiredSize();

        auto isHorizontal = IsHorizontal();
        double position = isHorizontal
            ? winrt::Canvas::GetLeft(thumb) + (thumb.ActualWidth() / 2.0)
            : winrt::Canvas::GetTop(thumb) + (thumb.ActualHeight() / 2.0);

        if (isHorizontal)
        {
            _toolTip.HorizontalOffset(position - desiredSize.Width / 2.0);
            _toolTip.VerticalOffset(DefaultMouseOffset);
        }
        else
        {
            _toolTip.HorizontalOffset(DefaultMouseOffset);
            _toolTip.VerticalOffset(position - desiredSize.Height / 2.0);
        }
    }
}
