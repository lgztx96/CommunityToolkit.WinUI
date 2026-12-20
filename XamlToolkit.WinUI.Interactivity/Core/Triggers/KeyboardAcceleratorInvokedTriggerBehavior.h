#pragma once

#include "KeyboardAcceleratorInvokedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Input.KeyboardAccelerator.Invoked"/> event of the keyboard accelerator it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Input.KeyboardAcceleratorInvokedEventArgs"/> of the event.
	/// </summary>
	/// <remarks>
	/// A <see cref="Microsoft.UI.Xaml.Input.KeyboardAccelerator"/> is not a <c>FrameworkElement</c>, so it has no <c>Loaded</c> and <c>Unloaded</c> events: the trigger
	/// is attached as soon as it is added to the behaviors of the accelerator, and it is never detached automatically.
	/// </remarks>
	struct KeyboardAcceleratorInvokedTriggerBehavior
		: KeyboardAcceleratorInvokedTriggerBehaviorT<KeyboardAcceleratorInvokedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="KeyboardAcceleratorInvokedTriggerBehavior"/> class.
		/// </summary>
		KeyboardAcceleratorInvokedTriggerBehavior();

		~KeyboardAcceleratorInvokedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator const& source) override;

		/// <summary>
		/// Marks the event as handled and executes the actions.
		/// </summary>
		/// <param name="sender">The keyboard accelerator that raised the event.</param>
		/// <param name="args">The event data.</param>
		void OnInvoked(
			winrt::Windows::Foundation::IInspectable const& sender,
			winrt::Microsoft::UI::Xaml::Input::KeyboardAcceleratorInvokedEventArgs const& args);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct KeyboardAcceleratorInvokedTriggerBehavior : KeyboardAcceleratorInvokedTriggerBehaviorT<KeyboardAcceleratorInvokedTriggerBehavior, implementation::KeyboardAcceleratorInvokedTriggerBehavior>
	{
		KeyboardAcceleratorInvokedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
