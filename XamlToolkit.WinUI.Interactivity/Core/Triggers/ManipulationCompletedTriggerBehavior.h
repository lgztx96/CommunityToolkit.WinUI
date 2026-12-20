#pragma once

#include "ManipulationCompletedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.UIElement.ManipulationCompleted"/> event of the element it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Input.ManipulationCompletedRoutedEventArgs"/> of the event.
	/// </summary>
	/// <remarks>
	/// The event is only raised if <see cref="Microsoft.UI.Xaml.UIElement.ManipulationMode"/> of the element enables a manipulation.
	/// </remarks>
	struct ManipulationCompletedTriggerBehavior
		: ManipulationCompletedTriggerBehaviorT<ManipulationCompletedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::UIElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ManipulationCompletedTriggerBehavior"/> class.
		/// </summary>
		ManipulationCompletedTriggerBehavior();

		~ManipulationCompletedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ManipulationCompletedTriggerBehavior : ManipulationCompletedTriggerBehaviorT<ManipulationCompletedTriggerBehavior, implementation::ManipulationCompletedTriggerBehavior>
	{
		ManipulationCompletedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
