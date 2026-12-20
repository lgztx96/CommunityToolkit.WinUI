#pragma once

#include "ColorPickerButton.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.UI.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct ColorPickerButton : ReferenceTracker<ColorPickerButton, ColorPickerButtonT>
	{
		ColorPickerButton();

		~ColorPickerButton();

		static void EnsureProperties();

		void OnApplyTemplate();

		wil::single_threaded_rw_property<winrt::XamlToolkit::WinUI::Controls::ColorPicker> ColorPicker;

		winrt::Style ColorPickerStyle() const
		{
			return GetValue(ColorPickerStyleProperty()).try_as<winrt::Style>();
		}

		void ColorPickerStyle(winrt::Style const& value)
		{
			SetValue(ColorPickerStyleProperty(), value);
		}

		static GlobalDependencyProperty ColorPickerStyleProperty;

		winrt::Style FlyoutPresenterStyle() const
		{
			return GetValue(FlyoutPresenterStyleProperty()).try_as<winrt::Style>();
		}

		void FlyoutPresenterStyle(winrt::Style const& value)
		{
			SetValue(FlyoutPresenterStyleProperty(), value);
		}

		static GlobalDependencyProperty FlyoutPresenterStyleProperty;

		winrt::Color SelectedColor() const
		{
			return winrt::unbox_value<winrt::Color>(GetValue(SelectedColorProperty()));
		}

		void SelectedColor(winrt::Color const& value)
		{
			SetValue(SelectedColorProperty(), winrt::box_value(value));
		}

		static GlobalDependencyProperty SelectedColorProperty;

	private:
		static void SelectedColorChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void ColorPicker_ColorChanged(winrt::Microsoft::UI::Xaml::Controls::ColorPicker const& sender, winrt::Microsoft::UI::Xaml::Controls::ColorChangedEventArgs const& args);

		winrt::fire_and_forget CheckeredBackgroundBorder_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		winrt::Microsoft::UI::Xaml::Controls::ColorPicker::ColorChanged_revoker _colorChangedRevoker;
		winrt::FrameworkElement::Loaded_revoker _checkeredLoadedRevoker;

		tracker_ref<winrt::Border> CheckeredBackgroundBorder{ this, winrt::Border{} };
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct ColorPickerButton : ColorPickerButtonT<ColorPickerButton, implementation::ColorPickerButton>
	{
		ColorPickerButton()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
