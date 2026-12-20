#pragma once

#include "PointerCanceledTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.UIElement.PointerCanceled"/> event of the element it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Input.PointerRoutedEventArgs"/> of the event.
	/// </summary>
	struct PointerCanceledTriggerBehavior
		: PointerCanceledTriggerBehaviorT<PointerCanceledTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::UIElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="PointerCanceledTriggerBehavior"/> class.
		/// </summary>
		PointerCanceledTriggerBehavior();

		~PointerCanceledTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct PointerCanceledTriggerBehavior : PointerCanceledTriggerBehaviorT<PointerCanceledTriggerBehavior, implementation::PointerCanceledTriggerBehavior>
	{
		PointerCanceledTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
