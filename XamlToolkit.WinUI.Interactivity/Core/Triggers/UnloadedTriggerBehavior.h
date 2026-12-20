#pragma once

#include "UnloadedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.FrameworkElement.Unloaded"/> event of the element it is attached to is raised.
	/// </summary>
	/// <remarks>
	/// <para>
	/// The actions are executed once each time the element is unloaded, and the parameter passed to them is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/>
	/// of the event. The <c>Unloaded</c> event is raised asynchronously, so it can be raised for an element that was removed from the tree and added
	/// back in the same tick: such a stale event is ignored. The sender passed to the actions is the element that raised the event, and not the
	/// <see cref="Behavior.AssociatedObject"/> of the trigger: a trigger that is attached through <see cref="Interaction"/> is detached when its
	/// element is unloaded, so its <see cref="Behavior.AssociatedObject"/> is already null when the actions are executed.
	/// </para>
	/// <para>
	/// An element that is added to a <c>Popup</c> that is open and removed in the same tick raises <c>Unloaded</c> without
	/// having raised <c>Loaded</c>, and the actions are executed once.
	/// </para>
	/// </remarks>
	struct UnloadedTriggerBehavior
		: UnloadedTriggerBehaviorT<UnloadedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::FrameworkElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="UnloadedTriggerBehavior"/> class.
		/// </summary>
		UnloadedTriggerBehavior();

		~UnloadedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;

	protected:
		/// <summary>Executes the actions when the element is unloaded.</summary>
		/// <param name="sender">The element that raised the event.</param>
		/// <param name="e">The data of the event.</param>
		void OnUnloaded(
			winrt::Windows::Foundation::IInspectable const& sender,
			winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct UnloadedTriggerBehavior : UnloadedTriggerBehaviorT<UnloadedTriggerBehavior, implementation::UnloadedTriggerBehavior>
	{
		UnloadedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
