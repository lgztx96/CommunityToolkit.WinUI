#pragma once

#include "SelectionChangedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.Primitives.Selector.SelectionChanged"/> event of the control it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.SelectionChangedEventArgs"/> of the event.
	/// </summary>
	struct SelectionChangedTriggerBehavior
		: SelectionChangedTriggerBehaviorT<SelectionChangedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::Primitives::Selector>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="SelectionChangedTriggerBehavior"/> class.
		/// </summary>
		SelectionChangedTriggerBehavior();

		~SelectionChangedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::Selector const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Primitives::Selector const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct SelectionChangedTriggerBehavior : SelectionChangedTriggerBehaviorT<SelectionChangedTriggerBehavior, implementation::SelectionChangedTriggerBehavior>
	{
		SelectionChangedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
