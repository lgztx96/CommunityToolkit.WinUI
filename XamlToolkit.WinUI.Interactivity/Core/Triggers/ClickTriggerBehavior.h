#pragma once

#include "ClickTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.Primitives.ButtonBase.Click"/> event of the button it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/> of the event.
	/// </summary>
	struct ClickTriggerBehavior
		: ClickTriggerBehaviorT<ClickTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::Primitives::ButtonBase>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ClickTriggerBehavior"/> class.
		/// </summary>
		ClickTriggerBehavior();

		~ClickTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ButtonBase const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::ButtonBase const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ClickTriggerBehavior : ClickTriggerBehaviorT<ClickTriggerBehavior, implementation::ClickTriggerBehavior>
	{
		ClickTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
