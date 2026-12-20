#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity
{
	/// <summary>
	/// Helpers to query whether a <see cref="FrameworkElement"/> is currently loaded.
	/// </summary>
	/// <remarks>
	/// The <c>Loaded</c> and <c>Unloaded</c> events are not reliable on their own: <c>Unloaded</c> is raised asynchronously,
	/// so when an element is removed from the tree and added back in the same tick it can be raised after <c>Loaded</c>,
	/// while the element is in fact still loaded. The events can only be used as triggers, and the actual state of the
	/// element has to be checked when they are raised (see https://github.com/microsoft/microsoft-ui-xaml/issues/8342).
	/// </remarks>
	struct ElementLoadState
	{
		/// <summary>
		/// Gets whether the platform confirms that an element is in the live tree and has already raised its <c>Loaded</c> event.
		/// </summary>
		/// <param name="element">The element to check.</param>
		/// <returns>
		/// Whether <paramref name="element"/> is loaded, or false if that can't be determined reliably.
		/// This is meant to ignore stale <c>Unloaded</c> events: when unsure, the event has to be treated as legitimate.
		/// </returns>
		static bool IsConfirmedLoaded(winrt::Microsoft::UI::Xaml::FrameworkElement const& element)
		{
			return element && element.IsLoaded();
		}

		/// <summary>
		/// Gets whether the <c>Loaded</c> event of an element has already been raised for the time it has been in the live tree.
		/// </summary>
		/// <param name="element">The element to check.</param>
		/// <returns>
		/// Whether a handler registered now for <c>Loaded</c> on <paramref name="element"/> would not get the event of the current load.
		/// </returns>
		/// <remarks>
		/// <c>IsLoaded</c> is the right check for this: it is false both when the element is not in the live tree
		/// and when it just entered it and its <c>Loaded</c> event is still pending (it is raised on the next tick), and in both cases
		/// a new handler gets the event.
		/// </remarks>
		static bool HasRaisedLoaded(winrt::Microsoft::UI::Xaml::FrameworkElement const& element)
		{
			return element && element.IsLoaded();
		}

		/// <summary>
		/// Gets whether an element is in the live tree, even if its <c>Loaded</c> event is still pending.
		/// </summary>
		/// <param name="element">The element to check.</param>
		/// <returns>Whether <paramref name="element"/> is in the live tree.</returns>
		/// <remarks>
		/// Both <see cref="FrameworkElement.Parent"/> and the parent in the visual tree are only returned for elements in the live
		/// tree, but the latter also covers the root element of a <c>ControlTemplate</c>, which has no <c>Parent</c>. The root
		/// of the live tree has no parent in either, so it is checked for separately.
		/// </remarks>
		static bool IsInLiveTree(winrt::Microsoft::UI::Xaml::FrameworkElement const& element)
		{
			if (!element)
			{
				return false;
			}

			if (winrt::Microsoft::UI::Xaml::Media::VisualTreeHelper::GetParent(element))
			{
				return true;
			}

			winrt::Microsoft::UI::Xaml::UIElement rootContent{ nullptr };
			if (const auto xamlRoot = element.XamlRoot())
			{
				rootContent = xamlRoot.Content();
			}

			return rootContent && element == rootContent;
		}
	};
}
