#pragma once

#include "UncheckedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.Primitives.ToggleButton.Unchecked"/> event of the button it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/> of the event.
	/// </summary>
	struct UncheckedTriggerBehavior
		: UncheckedTriggerBehaviorT<UncheckedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="UncheckedTriggerBehavior"/> class.
		/// </summary>
		UncheckedTriggerBehavior();

		~UncheckedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct UncheckedTriggerBehavior : UncheckedTriggerBehaviorT<UncheckedTriggerBehavior, implementation::UncheckedTriggerBehavior>
	{
		UncheckedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
