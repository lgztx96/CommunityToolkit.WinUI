#pragma once

#include "ImageFailedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.Image.ImageFailed"/> event of the image it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.ExceptionRoutedEventArgs"/> of the event.
	/// </summary>
	struct ImageFailedTriggerBehavior
		: ImageFailedTriggerBehaviorT<ImageFailedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::Image>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ImageFailedTriggerBehavior"/> class.
		/// </summary>
		ImageFailedTriggerBehavior();

		~ImageFailedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ImageFailedTriggerBehavior : ImageFailedTriggerBehaviorT<ImageFailedTriggerBehavior, implementation::ImageFailedTriggerBehavior>
	{
		ImageFailedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
