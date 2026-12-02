#include "pch.h"
#include "winrt_module_imports.h"
#include "Shimmer.h"
#if __has_include("Shimmer.g.cpp")
#include "Shimmer.g.cpp"
#endif
#include "../Diagnostics/ToolkitProfilerTracing.h"

#ifdef __INTELLISENSE__
#include <winrt/XamlToolkit.WinUI.h>
#endif

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
    Shimmer::Shimmer() : _animationStarted(false), _initialized(false)
    {
        DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
        Loaded({ this, &Shimmer::OnLoaded });
        Unloaded({ this, &Shimmer::OnUnloaded });
        XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
    }

    Shimmer::~Shimmer()
    {
        XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
    }

    void Shimmer::OnApplyTemplate()
    {
        base_type::OnApplyTemplate();

        _shape = GetTemplateChild(PART_Shape).try_as<winrt::Border>();
        if (_initialized == false && TryInitializationResource() && IsActive())
        {
            TryStartAnimation();
        }
    }

    void Shimmer::OnLoaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        if (_initialized == false && TryInitializationResource() && IsActive())
        {
            TryStartAnimation();
        }

        if (!_actualThemeChangedToken)
        {
            _actualThemeChangedToken = ActualThemeChanged({ this, &Shimmer::OnActualThemeChanged });
        }
    }

    void Shimmer::OnUnloaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        ActualThemeChanged(_actualThemeChangedToken);
        _actualThemeChangedToken = {};

        StopAnimation();

        if (_initialized && _shape)
        {
            winrt::ElementCompositionPreview::SetElementChildVisual(_shape, nullptr);

            _rectangleGeometry = nullptr;
            _shapeVisual = nullptr;
            _shimmerMaskGradient = nullptr;
            _gradientStop1 = nullptr;
            _gradientStop2 = nullptr;
            _gradientStop3 = nullptr;
            _gradientStop4 = nullptr;

            _initialized = false;
        }
    }

    void Shimmer::OnActualThemeChanged([[maybe_unused]] winrt::FrameworkElement const& sender, [[maybe_unused]] winrt::IInspectable const& args)
    {
        if (_initialized == false)
        {
            return;
        }

        SetGradientStopColorsByTheme();
    }

    bool Shimmer::TryInitializationResource()
    {
        if (_initialized)
        {
            return true;
        }

        if (_shape == nullptr || IsLoaded() == false)
        {
            return false;
        }

        auto compositor = winrt::XamlToolkit::WinUI::VisualExtensions::GetVisual(_shape).Compositor();

        _rectangleGeometry = compositor.CreateRoundedRectangleGeometry();
        _shapeVisual = compositor.CreateShapeVisual();
        _shimmerMaskGradient = compositor.CreateLinearGradientBrush();
        _gradientStop1 = compositor.CreateColorGradientStop();
        _gradientStop2 = compositor.CreateColorGradientStop();
        _gradientStop3 = compositor.CreateColorGradientStop();
        _gradientStop4 = compositor.CreateColorGradientStop();
        SetGradientAndStops();
        SetGradientStopColorsByTheme();
        _rectangleGeometry.CornerRadius(winrt::float2(static_cast<float>(CornerRadius().TopLeft)));
        auto spriteShape = compositor.CreateSpriteShape(_rectangleGeometry);
        spriteShape.FillBrush(_shimmerMaskGradient);
        _shapeVisual.Shapes().Append(spriteShape);
        winrt::ElementCompositionPreview::SetElementChildVisual(_shape, _shapeVisual);

        _initialized = true;
        return true;
    }

    void Shimmer::SetGradientAndStops()
    {
        _shimmerMaskGradient.StartPoint(winrt::float2(InitialStartPointX, 0.0f));
        _shimmerMaskGradient.EndPoint(winrt::float2(0.0f, 1.0f)); //Vector2.One

        _gradientStop1.Offset(0.273f);
        _gradientStop2.Offset(0.436f);
        _gradientStop3.Offset(0.482f);
        _gradientStop4.Offset(0.643f);

        auto colorStops = _shimmerMaskGradient.ColorStops();
        colorStops.Append(_gradientStop1);
        colorStops.Append(_gradientStop2);
        colorStops.Append(_gradientStop3);
        colorStops.Append(_gradientStop4);
    }

    void Shimmer::SetGradientStopColorsByTheme()
    {
        switch (ActualTheme())
        {
        case winrt::ElementTheme::Default:
        case winrt::ElementTheme::Dark:
            _gradientStop1.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 6.05 / 100), 255, 255, 255));
            _gradientStop2.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 3.26 / 100), 255, 255, 255));
            _gradientStop3.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 3.26 / 100), 255, 255, 255));
            _gradientStop4.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 6.05 / 100), 255, 255, 255));
            break;
        case winrt::ElementTheme::Light:
            _gradientStop1.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 5.37 / 100), 0, 0, 0));
            _gradientStop2.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 2.89 / 100), 0, 0, 0));
            _gradientStop3.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 2.89 / 100), 0, 0, 0));
            _gradientStop4.Color(winrt::Microsoft::UI::ColorHelper::FromArgb((uint8_t)(255 * 5.37 / 100), 0, 0, 0));
            break;
        }
    }

    void Shimmer::TryStartAnimation()
    {
        if (_animationStarted || _initialized == false || _shape == nullptr || _shapeVisual == nullptr || _rectangleGeometry == nullptr)
        {
            return;
        }

        auto rootVisual = winrt::XamlToolkit::WinUI::VisualExtensions::GetVisual(_shape);
        const auto compositor = rootVisual.Compositor();
        const auto duration = Duration();

        _sizeAnimation = compositor.CreateExpressionAnimation(L"rootVisual.Size");
        _sizeAnimation.SetReferenceParameter(L"rootVisual", rootVisual);

        _shapeVisual.StartAnimation(L"Size", _sizeAnimation);
        _rectangleGeometry.StartAnimation(L"Size", _sizeAnimation);

        _gradientStartPointAnimation = compositor.CreateVector2KeyFrameAnimation();
        _gradientStartPointAnimation.Duration(duration);
        _gradientStartPointAnimation.IterationBehavior(winrt::AnimationIterationBehavior::Forever);
        _gradientStartPointAnimation.InsertKeyFrame(0.0f, winrt::float2(InitialStartPointX, 0.0f));
        _gradientStartPointAnimation.InsertKeyFrame(1.0f, winrt::float2::zero());
        _shimmerMaskGradient.StartAnimation(L"StartPoint", _gradientStartPointAnimation);

        _gradientEndPointAnimation = compositor.CreateVector2KeyFrameAnimation();
        _gradientEndPointAnimation.Duration(duration);
        _gradientEndPointAnimation.IterationBehavior(winrt::AnimationIterationBehavior::Forever);
        _gradientEndPointAnimation.InsertKeyFrame(0.0f, winrt::float2(1.0f, 0.0f)); //Vector2.One
        _gradientEndPointAnimation.InsertKeyFrame(1.0f, winrt::float2(-InitialStartPointX, 1.0f));
        _shimmerMaskGradient.StartAnimation(L"EndPoint", _gradientEndPointAnimation);

        _animationStarted = true;
    }

    void Shimmer::StopAnimation()
    {
        if (_animationStarted == false)
        {
            return;
        }

        _shapeVisual.StopAnimation(L"Size");
        _rectangleGeometry.StopAnimation(L"Size");
        _shimmerMaskGradient.StopAnimation(L"StartPoint");
        _shimmerMaskGradient.StopAnimation(L"EndPoint");

        _sizeAnimation = nullptr;
        _gradientStartPointAnimation = nullptr;
        _gradientEndPointAnimation = nullptr;
        _animationStarted = false;
    }

    void Shimmer::PropertyChanged(winrt::DependencyObject const& s, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs e)
    {
        if (auto control = s.try_as<class_type>())
        {
            auto self = winrt::get_self<Shimmer>(control)->get_strong();
            if (self->IsActive())
            {
                self->StopAnimation();
                self->TryStartAnimation();
            }
            else
            {
                self->StopAnimation();
            }
        }
    }
}
