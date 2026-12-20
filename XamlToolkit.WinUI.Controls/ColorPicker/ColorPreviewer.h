#pragma once

#include "Primitives.ColorPreviewer.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/XamlToolkit.WinUI.Helpers.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::XamlToolkit::WinUI;
}

namespace winrt::XamlToolkit::WinUI::Controls::Primitives::implementation
{
	struct ColorPreviewer : ReferenceTracker<ColorPreviewer, ColorPreviewerT>
	{
		ColorPreviewer();

		~ColorPreviewer();

		static void EnsureProperties();

		static winrt::fire_and_forget final_release(std::unique_ptr<ColorPreviewer> self);

		void OnApplyTemplate();

		xtk::untyped_event<winrt::XamlToolkit::WinUI::HsvColor> ColorChangeRequested{ this };

		static GlobalDependencyProperty HsvColorProperty;

		winrt::XamlToolkit::WinUI::HsvColor HsvColor() const
		{
			return winrt::unbox_value<winrt::XamlToolkit::WinUI::HsvColor>(GetValue(HsvColorProperty()));
		}

		void HsvColor(winrt::XamlToolkit::WinUI::HsvColor const& value)
		{
			SetValue(HsvColorProperty(), winrt::box_value(value));
		}

		static GlobalDependencyProperty ShowAccentColorsProperty;

		bool ShowAccentColors() const
		{
			return winrt::unbox_value<bool>(GetValue(ShowAccentColorsProperty()));
		}

		void ShowAccentColors(bool value)
		{
			if (ShowAccentColors() != value)
			{
				SetValue(ShowAccentColorsProperty(), winrt::box_value(value));
			}
		}

	protected:
		virtual void OnDependencyPropertyChanged(winrt::IInspectable const& sender, winrt::DependencyPropertyChangedEventArgs const& args);

		virtual void OnColorChangeRequested(winrt::XamlToolkit::WinUI::HsvColor color);

	private:
		void ConnectEvents(bool connected);

		winrt::fire_and_forget CheckeredBackgroundBorder_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void PreviewBorder_PointerPressed(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e);

		bool eventsConnected = false;

		tracker_ref<winrt::Border> CheckeredBackgroundBorder{ this };
		tracker_ref<winrt::Border> N1PreviewBorder{ this };
		tracker_ref<winrt::Border> N2PreviewBorder{ this };
		tracker_ref<winrt::Border> P1PreviewBorder{ this };
		tracker_ref<winrt::Border> P2PreviewBorder{ this };
		winrt::event_token checkeredLoadedToken;
		winrt::event_token n1PointerPressedToken;
		winrt::event_token n2PointerPressedToken;
		winrt::event_token p1PointerPressedToken;
		winrt::event_token p2PointerPressedToken;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::Primitives::factory_implementation
{
	struct ColorPreviewer : ColorPreviewerT<ColorPreviewer, implementation::ColorPreviewer>
	{
		ColorPreviewer()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
