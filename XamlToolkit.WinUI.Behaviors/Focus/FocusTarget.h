#pragma once

#include "FocusTarget.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	/// <summary>
	/// A target for the FocusBehavior.
	/// </summary>
	struct FocusTarget : ReferenceTracker<FocusTarget, FocusTargetT>
	{
		FocusTarget();

		~FocusTarget();

		static void EnsureProperties();

		/// <summary>
		/// Gets or sets the control that will receive the focus.
		/// </summary>
		winrt::Control Control() const
		{
			return GetValue(ControlProperty()).try_as<winrt::Control>();
		}
		void Control(winrt::Control const& value)
		{
			SetValue(ControlProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Raised when Control property changed.
		/// It can change if we use x:Load on the control.
		/// </summary>
		xtk::untyped_event<winrt::IInspectable> ControlChanged{ this };

		static GlobalDependencyProperty ControlProperty;

	private:
		static void OnControlChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& args);
	};
}

namespace winrt::XamlToolkit::WinUI::Behaviors::factory_implementation
{
	struct FocusTarget : FocusTargetT<FocusTarget, implementation::FocusTarget>
	{
		FocusTarget()
		{
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::EnsureProperties();
		}
	};
}
