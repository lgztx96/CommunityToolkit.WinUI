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
        _isInternalResizeUpdate = true;
        try
        {
            DesiredWidth(GridLengthHelper::FromPixels(value));
        }
        catch (...)
        {
            _isInternalResizeUpdate = false;
            throw;
        }
        _isInternalResizeUpdate = false;
    }

    void DataColumn::SetActualColumnWidth(double value)
    {
        _actualColumnWidth = value;
    }

    void DataColumn::OnApplyTemplate()
    {
        DetachColumnSizer();

        _columnSizer = GetTemplateChild(PartColumnSizer).try_as<winrt::XamlToolkit::WinUI::Controls::ContentSizer>();

        AttachColumnSizer();

        // Get DataTable parent weak reference for when we manipulate columns.
        if (auto parent = winrt::XamlToolkit::WinUI::DependencyObjectEx::FindAscendant<winrt::XamlToolkit::Labs::WinUI::DataTable>(*this))
        {
            _parent = winrt::make_weak(parent);
        }

        base_type::OnApplyTemplate();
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
        _columnSizer.ManipulationStarted(_columnSizerManipulationStartedToken);
        _columnSizer.ManipulationDelta(_columnSizerManipulationDeltaToken);
        _columnSizer.ManipulationCompleted(_columnSizerManipulationCompletedToken);

        _columnSizerManipulationStartedToken = {};
        _columnSizerManipulationDeltaToken = {};
        _columnSizerManipulationCompletedToken = {};
        _isManipulationResizing = false;
    }

    void DataColumn::ColumnSizer_ManipulationStarted([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::ManipulationStartedRoutedEventArgs const& e)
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

        auto width = _resizeStartWidth + horizontalChange;

        // PART_ColumnSizer is hosted inside this column. If an interactive
        // resize is allowed to reduce the entire column below the sizer's own
        // width, the parent clips the sizer and the user cannot drag it back.
        // Keep this clamp local to pointer resizing so setting DesiredWidth to
        // zero programmatically retains its existing meaning.
        const auto interactiveMinWidth = std::max<double>(MinWidth(), _columnSizer.ActualWidth());
        width = std::max<double>(width, interactiveMinWidth);
        if (std::isfinite(MaxWidth()))
        {
            width = std::min<double>(width, MaxWidth());
        }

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

    void DataColumn::ApplyDesiredWidth([[maybe_unused]] GridLength const& value)
    {
        if (!_isInternalResizeUpdate)
        {
            InvalidateMeasure();
        }

        auto parent = _parent.get();
        if (parent == nullptr)
        {
            parent = winrt::XamlToolkit::WinUI::DependencyObjectEx::FindAscendant<winrt::XamlToolkit::Labs::WinUI::DataTable>(*this);
            if (parent == nullptr)
            {
                return;
            }

            _parent = winrt::make_weak(parent);
        }

        auto parentImpl = winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataTable>(parent);
        // A changed pixel width is a new measure constraint. TextBlock decides
        // whether TextTrimming is necessary during Measure, so arranging rows
        // alone would retain an ellipsis computed for the previous width.
        parentImpl->ColumnWidthChanged();
    }

    void DataColumn::DesiredWidth_PropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
    {
        // The dependency property is the single source of truth. Its callback
        // only schedules the required layout work.
        if (auto col = d.try_as<winrt::XamlToolkit::Labs::WinUI::DataColumn>())
        {
            winrt::get_self<winrt::XamlToolkit::Labs::WinUI::implementation::DataColumn>(col)->ApplyDesiredWidth(col.DesiredWidth());
        }
    }
}
