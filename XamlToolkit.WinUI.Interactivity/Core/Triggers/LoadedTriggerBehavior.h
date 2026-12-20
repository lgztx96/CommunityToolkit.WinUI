#pragma once

#include "LoadedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.FrameworkElement.Loaded"/> event of the element it is attached to is raised.
	/// </summary>
	/// <remarks>
	/// <para>
	/// The actions are executed once each time the element is loaded, including when it is loaded again after it was unloaded. If the trigger is
	/// attached to an element that is already loaded (which is also what happens when a trigger declared in markup is attached again after its
	/// element was unloaded and loaded again), the actions are executed immediately, and the parameter passed to them is null
	/// (when the element is loaded after the trigger was attached it is the <see cref="Microsoft.UI.Xaml.RoutedEventArgs"/> of the event). This is different from an
	/// <see cref="EventTriggerBehavior"/> for the <c>Loaded</c> event, which doesn't execute its actions when the element is loaded again.
	/// </para>
	/// </remarks>
	struct LoadedTriggerBehavior
		: LoadedTriggerBehaviorT<LoadedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::FrameworkElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="LoadedTriggerBehavior"/> class.
		/// </summary>
		LoadedTriggerBehavior();

		~LoadedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct LoadedTriggerBehavior : LoadedTriggerBehaviorT<LoadedTriggerBehavior, implementation::LoadedTriggerBehavior>
	{
		LoadedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
