#pragma once

#include "ControlSizeTrigger.g.h"
#include <microsoft.ui.xaml.hosting.referencetracker.h>

#if defined(__MINGW32__)
#ifndef XTK_REFERENCE_TRACKER_EXTENSION_UUID
#define XTK_REFERENCE_TRACKER_EXTENSION_UUID
__CRT_UUID_DECL(IReferenceTrackerExtension,
	0x4e897caa, 0x59d5, 0x4613, 0x8f, 0x8c, 0xf7, 0xeb, 0xd1, 0xf3, 0x99, 0xb0)
#endif
#endif

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <limits>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct ControlSizeTrigger : ControlSizeTriggerT<ControlSizeTrigger, ::IReferenceTrackerExtension>
	{
		ControlSizeTrigger();

		~ControlSizeTrigger();

		static winrt::fire_and_forget final_release(std::unique_ptr<ControlSizeTrigger> self);

		bool CanTrigger() const { return winrt::unbox_value<bool>(GetValue(CanTriggerProperty())); }
		void CanTrigger(bool value) const { SetValue(CanTriggerProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> CanTriggerProperty;

		double MaxWidth() const { return winrt::unbox_value<double>(GetValue(MaxWidthProperty())); }
		void MaxWidth(double value) const { SetValue(MaxWidthProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> MaxWidthProperty;

		double MinWidth() const { return winrt::unbox_value<double>(GetValue(MinWidthProperty())); }
		void MinWidth(double value) const { SetValue(MinWidthProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> MinWidthProperty;

		double MaxHeight() const { return winrt::unbox_value<double>(GetValue(MaxHeightProperty())); }
		void MaxHeight(double value) const { SetValue(MaxHeightProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> MaxHeightProperty;

		double MinHeight() const { return winrt::unbox_value<double>(GetValue(MinHeightProperty())); }
		void MinHeight(double value) const { SetValue(MinHeightProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> MinHeightProperty;

		winrt::FrameworkElement TargetElement() const { return winrt::unbox_value<winrt::FrameworkElement>(GetValue(TargetElementProperty())); }
		void TargetElement(winrt::FrameworkElement const& value) const { SetValue(TargetElementProperty(), winrt::box_value(value)); }

		static const wil::single_threaded_property<winrt::DependencyProperty> TargetElementProperty;

		wil::single_threaded_property<bool> IsActive;

		// Handle event to get current values
		void OnTargetElementSizeChanged(winrt::IInspectable const& sender, winrt::SizeChangedEventArgs const& e);

		void UpdateTargetElement(winrt::FrameworkElement const& oldValue, winrt::FrameworkElement const& newValue);

		// Logic to evaluate and apply trigger value
		void UpdateTrigger();

	private:
		static void OnTargetElementPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnValuePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const&);

		winrt::event_token _sizeChangedToken;

		winrt::weak_ref<winrt::FrameworkElement> _targetElement;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct ControlSizeTrigger : ControlSizeTriggerT<ControlSizeTrigger, implementation::ControlSizeTrigger>
	{
	};
}
