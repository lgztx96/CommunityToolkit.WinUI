#pragma once

#include "CheckedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.Primitives.ToggleButton.Checked"/> event of the button it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/> of the event.
	/// </summary>
	struct CheckedTriggerBehavior
		: CheckedTriggerBehaviorT<CheckedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="CheckedTriggerBehavior"/> class.
		/// </summary>
		CheckedTriggerBehavior();

		~CheckedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ToggleButton const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct CheckedTriggerBehavior : CheckedTriggerBehaviorT<CheckedTriggerBehavior, implementation::CheckedTriggerBehavior>
	{
		CheckedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
