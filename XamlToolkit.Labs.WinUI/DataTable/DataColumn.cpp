#include "pch.h"
#include "winrt_module_imports.h"
#include "DataColumn.h"
#if __has_include("DataColumn.g.cpp")
#include "DataColumn.g.cpp"
#endif
#include "../Diagnostics/ToolkitProfilerTracing.h"
#include "../../XamlToolkit.WinUI/common.h"
#include "DataTable.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
    winrt::GridLength DataColumn::DesiredWidth() const
    {
        return winrt::unbox_value<winrt::GridLength>(GetValue(DesiredWidthProperty()));
    }

    void DataColumn::DesiredWidth(winrt::GridLength value)
    {
        SetValue(DesiredWidthProperty(), winrt::box_value(value));
    }

    const wil::single_threaded_property<winrt::DependencyProperty> DataColumn::DesiredWidthProperty =
        winrt::DependencyProperty::Register(
            L"DesiredWidth",
            winrt::xaml_typename<winrt::GridLength>(), 
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata(winrt::box_value(winrt::GridLengthHelper::Auto()), &DataColumn::DesiredWidth_PropertyChanged ));

    winrt::Microsoft::UI::Xaml::Style DataColumn::ColumnSizerStyle() const
    {
        return GetValue(ColumnSizerStyleProperty).try_as<winrt::Microsoft::UI::Xaml::Style>();
    }

    void DataColumn::ColumnSizerStyle(winrt::Microsoft::UI::Xaml::Style const& value)
    {
        SetValue(ColumnSizerStyleProperty, value);
    }

    const wil::single_threaded_property<DependencyProperty> DataColumn::ColumnSizerStyleProperty =
        DependencyProperty::Register(L"ColumnSizerStyle",
                                     winrt::xaml_typename<winrt::Microsoft::UI::Xaml::Style>(),
                                     winrt::xaml_typename<class_type>(),
                                     PropertyMetadata(nullptr));

    bool DataColumn::CanResize() const
    {
        return winrt::unbox_value<bool>(GetValue(CanResizeProperty()));
    }

    void DataColumn::CanResize(bool value)
    {
        SetValue(CanResizeProperty(), winrt::box_value(value));
    }

    const wil::single_threaded_property<winrt::DependencyProperty> DataColumn::CanResizeProperty =
        winrt::DependencyProperty::Register(
            L"CanResize",
            winrt::xaml_typename<bool>(),
            winrt::xaml_typename<class_type>(),
            winrt::PropertyMetadata(winrt::box_value(false)));

    DataColumn::DataColumn()
    {
        DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
        Loaded({ this, &DataColumn::DataColumn_Loaded });
        Unloaded({ this, &DataColumn::DataColumn_Unloaded });
        XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
    }

    DataColumn::~DataColumn()
    {
    	XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
    }

    winrt::GridLength DataColumn::CurrentWidth() const
    {
        return DesiredWidth();
    }

    double DataColumn::ActualColumnWidth() const
    {
        return _actualColumnWidth;
    }

    void DataColumn::SetCurrentWidth(double value)
    {
        // A user resize resolves Auto/Star columns to pixels. Write that result
        // back to the dependency property so XAML, bindings, persistence, and
        // the layout engine all observe the same authoritative value.
        DesiredWidth(GridLengthHelper::FromPixels(value));
    }

    void DataColumn::SetActualColumnWidth(double value)
    {
        _actualColumnWidth = value;
    }

    void DataColumn::OnApplyTemplate()
    {
        DetachColumnSizer();

        _headerContent = GetTemplateChild(L"PART_HeaderContent").try_as<winrt::Microsoft::UI::Xaml::Controls::ContentPresenter>();
        _columnSizer = GetTemplateChild(PartColumnSizer).try_as<winrt::XamlToolkit::WinUI::Controls::ContentSizer>();

        AttachColumnSizer();

        base_type::OnApplyTemplate();
    }

    winrt::Size DataColumn::MeasureOverride(winrt::Size const& availableSize)
    {
        if (_headerContent)
        {
            double contentLimit = availableSize.Width;
            if (std::isfinite(contentLimit))
            {
                double sizerWidth = 0;
                if (_columnSizer && _columnSizer.Visibility() == winrt::Visibility::Visible)
                {
                    _columnSizer.Measure({ std::numeric_limits<float>::infinity(), availableSize.Height });
                    sizerWidth = _columnSizer.DesiredSize().Width;
                }
                auto const border = BorderThickness();
                // Reserve the grip before measuring the header. A button's
                // intrinsic width must not push the grip out of the column.
                contentLimit = std::max(0.0, contentLimit - sizerWidth - border.Left - border.Right);
            }
            // Unconstrained Auto measurements also clear the previous cap.
            if (_headerContent.MaxWidth() != contentLimit)
            {
                _headerContent.MaxWidth(contentLimit);
            }
        }

        return base_type::MeasureOverride(availableSize);
    }

    void DataColumn::DataColumn_Loaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        AttachColumnSizer();
    }

    void DataColumn::DataColumn_Unloaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        DetachColumnSizer();
        _parent = {};
    }

    void DataColumn::AttachColumnSizer()
    {
        if (!_columnSizer || _columnSizerManipulationStartedToken.value != 0)
        {
            return;
        }

        // DataColumn owns DesiredWidth. Use the sizer only to report drag
        // input and keep the template part from holding the column alive.
        _columnSizer.TargetControl(nullptr);
        _columnSizerManipulationStartingToken = _columnSizer.ManipulationStarting({ this, &DataColumn::ColumnSizer_ManipulationStarting });
        _columnSizerManipulationStartedToken = _columnSizer.ManipulationStarted({ this, &DataColumn::ColumnSizer_ManipulationStarted });
        _columnSizerManipulationDeltaToken = _columnSizer.ManipulationDelta({ this, &DataColumn::ColumnSizer_ManipulationDelta });
        _columnSizerManipulationCompletedToken = _columnSizer.ManipulationCompleted({ this, &DataColumn::ColumnSizer_ManipulationCompleted });
    }

    void DataColumn::DetachColumnSizer()
    {
        if (!_columnSizer)
        {
            return;
        }

        _columnSizer.TargetControl(nullptr);
        _columnSizer.ManipulationStarting(_columnSizerManipulationStartingToken);
        _columnSizer.ManipulationStarted(_columnSizerManipulationStartedToken);
        _columnSizer.ManipulationDelta(_columnSizerManipulationDeltaToken);
        _columnSizer.ManipulationCompleted(_columnSizerManipulationCompletedToken);

        _columnSizerManipulationStartingToken = {};
        _columnSizerManipulationStartedToken = {};
        _columnSizerManipulationDeltaToken = {};
        _columnSizerManipulationCompletedToken = {};
        _isManipulationResizing = false;
    }

    winrt::XamlToolkit::Labs::WinUI::DataTable DataColumn::ParentTable()
    {
        auto parent = _parent.get();
        if (parent == nullptr)
        {
            parent = winrt::XamlToolkit::WinUI::DependencyObjectEx::FindAscendant<winrt::XamlToolkit::Labs::WinUI::DataTable>(*this);
            if (parent != nullptr)
            {
                _parent = winrt::make_weak(parent);
            }
        }
        return parent;
    }

    void DataColumn::ColumnSizer_ManipulationStarting(winrt::IInspectable const&, winrt::ManipulationStartingRoutedEventArgs const& e)
    {
        if (auto parent = ParentTable())
        {
            // The template part moves during layout. Use the table's
            // coordinate space for the whole gesture.
            e.Container(parent);
        }
    }

    void DataColumn::ColumnSizer_ManipulationStarted([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::ManipulationStartedRoutedEventArgs const& e)
    {
        auto parent = ParentTable();
        if (parent == nullptr)
        {
            return;
        }

        auto parentImpl = winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataTable>(parent);
        _resizeStartWidth = parentImpl->BeginColumnResize(*this);
        _isManipulationResizing = true;
    }

    void DataColumn::ColumnSizer_ManipulationDelta([[maybe_unused]] winrt::Windows::Foundation::IInspectable const& sender, winrt::ManipulationDeltaRoutedEventArgs const& e)
    {
        auto parent = _parent.get();
        if (!_isManipulationResizing || parent == nullptr || _columnSizer == nullptr)
        {
            return;
        }

        const auto dragIncrement = _columnSizer.DragIncrement();
        auto horizontalChange = std::trunc(e.Cumulative().Translation.X / dragIncrement) * dragIncrement;
        if (FlowDirection() == winrt::FlowDirection::RightToLeft)
        {
            horizontalChange *= -1;
        }

        // The grip slot and header padding must both fit in the resized column.
        // Programmatic changes to DesiredWidth remain independent of this limit.
        const auto padding = Padding();
        const auto margin = _columnSizer.Margin();
        const auto gripWidth = std::max(_columnSizer.ActualWidth(), _columnSizer.MinWidth())
            + margin.Left + margin.Right;
        const auto maximum = MaxWidth();
        const auto minimum = std::min(maximum, std::max(MinWidth(), gripWidth + padding.Left + padding.Right));
        const auto width = std::clamp(_resizeStartWidth + horizontalChange, minimum, maximum);

        const auto currentWidth = DesiredWidth();
        if (currentWidth.GridUnitType != GridUnitType::Pixel || currentWidth.Value != width)
        {
            SetCurrentWidth(width);
        }
    }

    void DataColumn::ColumnSizer_ManipulationCompleted([[maybe_unused]] winrt::Windows::Foundation::IInspectable const& sender, [[maybe_unused]] winrt::ManipulationCompletedRoutedEventArgs const& e)
    {
        _isManipulationResizing = false;

        if (auto parent = _parent.get())
        {
            // Ensure the final persisted width receives a complete layout pass
            // even when the last manipulation delta was coalesced.
            winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataTable>(parent)->ColumnWidthChanged();
        }
    }

    void DataColumn::ApplyDesiredWidth()
    {
        // Remeasure the header while the pointer is down as well. A stale
        // desired size can position the grip outside the new arrange slot.
        InvalidateMeasure();
        if (auto parent = ParentTable())
        {
            winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataTable>(parent)->ColumnWidthChanged();
        }
    }

    void DataColumn::DesiredWidth_PropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
    {
        // The dependency property is the single source of truth. Its callback
        // only schedules the required layout work.
        if (auto col = d.try_as<winrt::XamlToolkit::Labs::WinUI::DataColumn>())
        {
            winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataColumn>(col)->ApplyDesiredWidth();
        }
    }
}
