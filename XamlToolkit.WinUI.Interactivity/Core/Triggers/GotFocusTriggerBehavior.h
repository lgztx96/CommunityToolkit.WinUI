#pragma once

#include "GotFocusTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.UIElement.GotFocus"/> event of the element it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/> of the event.
	/// </summary>
	struct GotFocusTriggerBehavior
		: GotFocusTriggerBehaviorT<GotFocusTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::UIElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="GotFocusTriggerBehavior"/> class.
		/// </summary>
		GotFocusTriggerBehavior();

		~GotFocusTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct GotFocusTriggerBehavior : GotFocusTriggerBehaviorT<GotFocusTriggerBehavior, implementation::GotFocusTriggerBehavior>
	{
		GotFocusTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
