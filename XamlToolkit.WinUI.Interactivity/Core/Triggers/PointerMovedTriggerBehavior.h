#pragma once

#include "PointerMovedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.UIElement.PointerMoved"/> event of the element it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Input.PointerRoutedEventArgs"/> of the event.
	/// </summary>
	struct PointerMovedTriggerBehavior
		: PointerMovedTriggerBehaviorT<PointerMovedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::UIElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="PointerMovedTriggerBehavior"/> class.
		/// </summary>
		PointerMovedTriggerBehavior();

		~PointerMovedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::UIElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct PointerMovedTriggerBehavior : PointerMovedTriggerBehaviorT<PointerMovedTriggerBehavior, implementation::PointerMovedTriggerBehavior>
	{
		PointerMovedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
