#pragma once

#include "ContentSizer.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "../SizerBase.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct ContentSizer : ContentSizerT<ContentSizer, implementation::SizerBase>
	{
		static void EnsureProperties();

		ContentSizer();

		~ContentSizer();

		bool IsDragInverted() const { return winrt::unbox_value<bool>(GetValue(IsDragInvertedProperty())); }
		void IsDragInverted(bool value) { SetValue(IsDragInvertedProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty IsDragInvertedProperty;

		winrt::FrameworkElement TargetControl() const { return winrt::unbox_value<winrt::FrameworkElement>(GetValue(TargetControlProperty())); }
		void TargetControl(winrt::FrameworkElement const& value) { SetValue(TargetControlProperty(), value); }

		static GlobalDependencyProperty TargetControlProperty;

		void OnLoaded(winrt::RoutedEventArgs const& e);

		void OnDragStarting();

		bool OnDragHorizontal(double horizontalChange);

		bool OnDragVertical(double verticalChange);

	private:
		double _currentSize;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct ContentSizer : ContentSizerT<ContentSizer, implementation::ContentSizer>
	{
		ContentSizer()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
