#pragma once

#include "SizeChangedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.FrameworkElement.SizeChanged"/> event of the element it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.SizeChangedEventArgs"/> of the event.
	/// </summary>
	struct SizeChangedTriggerBehavior
		: SizeChangedTriggerBehaviorT<SizeChangedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::FrameworkElement>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="SizeChangedTriggerBehavior"/> class.
		/// </summary>
		SizeChangedTriggerBehavior();

		~SizeChangedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::FrameworkElement const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct SizeChangedTriggerBehavior : SizeChangedTriggerBehaviorT<SizeChangedTriggerBehavior, implementation::SizeChangedTriggerBehavior>
	{
		SizeChangedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
