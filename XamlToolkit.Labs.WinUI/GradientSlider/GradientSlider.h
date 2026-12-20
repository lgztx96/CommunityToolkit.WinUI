#pragma once

#include "GradientSlider.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#include <map>
#else
import winrt.XamlToolkit.Labs.WinUI;
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::System;
	using namespace ::winrt::Microsoft::UI;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Shapes;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct GradientSlider : ReferenceTracker<GradientSlider, GradientSliderT>
	{
	private:
		static constexpr auto ContainerCanvasPartName = L"ContainerCanvas";
		static constexpr auto PlaceholderThumbPartName = L"PlaceholderThumb";
		static constexpr auto BackgroundRectanglePartName = L"BackgroundRectangle";

		static constexpr auto CommonStatesGroupName = L"CommonStates";
		static constexpr auto NormalStateName = L"Normal";
		static constexpr auto PointerOverStateName = L"PointerOver";
		static constexpr auto DisabledStateName = L"Disabled";

		tracker_ref<winrt::Canvas> _containerCanvas{ this };
		tracker_ref<winrt::Thumb> _placeholderThumb{ this };
		winrt::Rectangle _backgroundRectangle{ nullptr };

		std::map<winrt::GradientStop, winrt::XamlToolkit::Labs::WinUI::GradientSliderThumb> _stopThumbs;
		std::map<winrt::GradientStop, int64_t> _stopCallbacks;

		winrt::Point _dragPosition;
		tracker_ref<winrt::XamlToolkit::Labs::WinUI::GradientSliderThumb> _draggingThumb{ this };
	public:
		GradientSlider();

		~GradientSlider();

		void OnApplyTemplate();

		static void EnsureProperties();

		winrt::GradientStopCollection GradientStops() const;

		void GradientStops(winrt::GradientStopCollection const& value);

		bool IsAddStopsEnabled() const;

		void IsAddStopsEnabled(bool value);

		static GlobalDependencyProperty GradientStopsProperty;

		static GlobalDependencyProperty IsAddStopsEnabledProperty;

	private:
		static void GradientStopsChangedCallback(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void OnThumbDragStarted(winrt::DragStartedEventArgs const& e);
		void OnThumbDragCompleted(winrt::DragCompletedEventArgs const& e);
		void OnValueChanged();

		void ContainerCanvas_SizeChanged(winrt::IInspectable const& sender, winrt::SizeChangedEventArgs const& e);

		winrt::XamlToolkit::Labs::WinUI::GradientSliderThumb AddStopThumb(GradientStop const& stop);
		void RemoveStopThumb(GradientStop const& stop);
		void RefreshThumbs();
		void ClearThumbs();
		void SyncThumbs();
		void SyncBackground();

		void OnGradientStopOffsetChanged(winrt::DependencyObject const& d, winrt::DependencyProperty const& e);
		void UpdateThumbPosition(winrt::XamlToolkit::Labs::WinUI::GradientSliderThumb const& thumb);

		void Thumb_DragStarted(winrt::IInspectable const& sender, winrt::DragStartedEventArgs const& e);
		void Thumb_DragDelta(winrt::IInspectable const& sender, winrt::DragDeltaEventArgs const& e);
		void Thumb_DragCompleted(winrt::IInspectable const& sender, winrt::DragCompletedEventArgs const& e);
		void Thumb_KeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e);
		void Thumb_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);
		void Thumb_RightTapped(winrt::IInspectable const& sender, winrt::RightTappedRoutedEventArgs const& e);

		void ContainerCanvas_PointerEntered(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void ContainerCanvas_PointerMoved(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void ContainerCanvas_PointerExited(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void ContainerCanvas_PointerPressed(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void ContainerCanvas_PointerReleased(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);

		bool IsPointerOverThumb(double position);
		void HandleThumbDragging(winrt::XamlToolkit::Labs::WinUI::GradientSliderThumb const& thumb, winrt::Point position);

	public:
		winrt::event_token ThumbDragStarted(winrt::DragStartedEventHandler const& handler);
		void ThumbDragStarted(winrt::event_token const& token);

		winrt::event_token ThumbDragCompleted(winrt::DragCompletedEventHandler const& handler);
		void ThumbDragCompleted(winrt::event_token const& token);

		xtk::untyped_event<winrt::IInspectable> ValueChanged{ this };

		void Refresh();

	private:
		winrt::event_token _containerCanvasSizeChangedToken;
		winrt::event_token _containerCanvasPointerEnteredToken;
		winrt::event_token _containerCanvasPointerMovedToken;
		winrt::event_token _containerCanvasPointerExitedToken;
		winrt::event_token _containerCanvasPointerPressedToken;
		winrt::event_token _containerCanvasPointerReleasedToken;

		::event_source<winrt::DragStartedEventHandler> _thumbDragStarted{ this };
		::event_source<winrt::DragCompletedEventHandler> _thumbDragCompleted{ this };
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct GradientSlider : GradientSliderT<GradientSlider, implementation::GradientSlider>
	{
		GradientSlider()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
