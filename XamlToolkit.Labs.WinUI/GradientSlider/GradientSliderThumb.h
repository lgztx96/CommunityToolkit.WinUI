#pragma once

#include "GradientSliderThumb.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct GradientSliderThumb : ReferenceTracker<GradientSliderThumb, GradientSliderThumbT>
	{
		static constexpr auto ColorPickerPartName = L"PART_ColorPicker";
		static constexpr auto BorderPartName = L"PART_Border";

		static constexpr auto CommonStatesGroupName = L"CommonStates";
		static constexpr auto NormalStateName = L"Normal";
		static constexpr auto PointerOverStateName = L"PointerOver";
		static constexpr auto PressedStateName = L"Pressed";
		static constexpr auto DisabledStateName = L"Disabled";

		GradientSliderThumb();

		~GradientSliderThumb();

		void OnApplyTemplate();

		static void EnsureProperties();

		winrt::GradientStop GradientStop() const
		{
			return GetValue(GradientStopProperty()).try_as<winrt::GradientStop>();
		}

		void GradientStop(winrt::GradientStop const& value)
		{
			SetValue(GradientStopProperty(), winrt::box_value(value));
		}

		static inline GlobalDependencyProperty GradientStopProperty;

		winrt::event_token DragStarted(winrt::DragStartedEventHandler const& handler);
		void DragStarted(winrt::event_token const& token);

		winrt::event_token DragDelta(winrt::DragDeltaEventHandler const& handler);
		void DragDelta(winrt::event_token const& token);

		winrt::event_token DragCompleted(winrt::DragCompletedEventHandler const& handler);
		void DragCompleted(winrt::event_token const& token);

	private:
		void GradientSliderThumb_PointerEntered(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_PointerExited(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_PointerPressed(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_PointerMoved(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_PointerReleased(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_PointerCanceled(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);
		void GradientSliderThumb_IsEnabledChanged(winrt::IInspectable const& sender, winrt::DependencyPropertyChangedEventArgs const& e);
		void ColorPicker_ColorChanged(winrt::Microsoft::UI::Xaml::Controls::ColorPicker const& sender, winrt::Microsoft::UI::Xaml::Controls::ColorChangedEventArgs const& args);
		void GradientSliderThumb_Tapped(winrt::IInspectable const& sender, winrt::TappedRoutedEventArgs const& e);

		winrt::event_token _pointerEnteredToken;
		winrt::event_token _pointerExitedToken;
		winrt::event_token _pointerPressedToken;
		winrt::event_token _pointerMovedToken;
		winrt::event_token _pointerReleasedToken;
		winrt::event_token _pointerCanceledToken;
		winrt::event_token _isEnabledChangedToken;
		winrt::event_token _tappedToken;

		::event_source<winrt::DragStartedEventHandler> _dragStarted{ this };
		::event_source<winrt::DragDeltaEventHandler> _dragDelta{ this };
		::event_source<winrt::DragCompletedEventHandler> _dragCompleted{ this };

		tracker_ref<winrt::Border> _border{ this };
		tracker_ref<winrt::Microsoft::UI::Xaml::Controls::ColorPicker> _colorPicker{ this };
		bool _pointerOver{ false };
		bool _pressed{ false };
		bool _isDragging{ false };
		winrt::Point _dragStartPosition;
		winrt::Point _lastPosition;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct GradientSliderThumb : GradientSliderThumbT<GradientSliderThumb, implementation::GradientSliderThumb>
	{
		GradientSliderThumb()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
