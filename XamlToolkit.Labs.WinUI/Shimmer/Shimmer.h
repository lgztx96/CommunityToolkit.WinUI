#pragma once

#include "Shimmer.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <chrono>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
	using namespace ::winrt::Microsoft::UI::Xaml::Shapes;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct Shimmer : ReferenceTracker<Shimmer, ShimmerT>
	{
		static constexpr float InitialStartPointX = -7.92f;
		static constexpr std::wstring_view PART_Shape = L"Shape";

		Shimmer();

		~Shimmer();

		void OnApplyTemplate();

		static void EnsureProperties();

		static void PropertyChanged(winrt::DependencyObject const& s, winrt::DependencyPropertyChangedEventArgs e);

		static inline GlobalDependencyProperty DurationProperty;

		winrt::TimeSpan Duration() const
		{
			return winrt::unbox_value<winrt::TimeSpan>(GetValue(DurationProperty()));
		}

		void Duration(winrt::TimeSpan const& value)
		{
			SetValue(DurationProperty(), winrt::box_value(value));
		}

		static inline GlobalDependencyProperty IsActiveProperty;

		bool IsActive() const
		{
			return winrt::unbox_value<bool>(GetValue(IsActiveProperty()));
		}

		void IsActive(bool value)
		{
			SetValue(IsActiveProperty(), winrt::box_value(value));
		}

	private:
		void OnLoaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void OnUnloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void OnActualThemeChanged(winrt::FrameworkElement const& sender, winrt::IInspectable const& args);

		bool TryInitializationResource();

		void SetGradientAndStops();

		void SetGradientStopColorsByTheme();

		void TryStartAnimation();

		void StopAnimation();

	private:
		tracker_ref<winrt::ExpressionAnimation> _sizeAnimation{ this };
		tracker_ref<winrt::Vector2KeyFrameAnimation> _gradientStartPointAnimation{ this };
		tracker_ref<winrt::Vector2KeyFrameAnimation> _gradientEndPointAnimation{ this };
		tracker_ref<winrt::CompositionColorGradientStop> _gradientStop1{ this };
		tracker_ref<winrt::CompositionColorGradientStop> _gradientStop2{ this };
		tracker_ref<winrt::CompositionColorGradientStop> _gradientStop3{ this };
		tracker_ref<winrt::CompositionColorGradientStop> _gradientStop4{ this };
		tracker_ref<winrt::CompositionRoundedRectangleGeometry> _rectangleGeometry{ this };
		tracker_ref<winrt::ShapeVisual> _shapeVisual{ this };
		tracker_ref<winrt::CompositionLinearGradientBrush> _shimmerMaskGradient{ this };
		tracker_ref<winrt::Border> _shape{ this };
		bool _initialized;
		bool _animationStarted;

		winrt::event_token _actualThemeChangedToken;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct Shimmer : ShimmerT<Shimmer, implementation::Shimmer>
	{
		Shimmer()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
