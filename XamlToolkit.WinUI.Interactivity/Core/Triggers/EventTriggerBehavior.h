#pragma once

#include "EventTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "../../Trigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A behavior that listens for a specified event on its source and executes its actions when that event is fired.
	/// </summary>
	struct EventTriggerBehavior : EventTriggerBehaviorT<EventTriggerBehavior, winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger>
	{
		static void EnsureProperties();

		/// <summary>
		/// Identifies the <seealso cref="EventName"/> dependency property.
		/// </summary>
		static GlobalDependencyProperty EventNameProperty;

		/// <summary>
		/// Identifies the <seealso cref="SourceObject"/> dependency property.
		/// </summary>
		static GlobalDependencyProperty SourceObjectProperty;

		EventTriggerBehavior();

		~EventTriggerBehavior();

		/// <summary>
		/// Gets or sets the name of the event to listen for. This is a dependency property.
		/// </summary>
		/// <remarks>
		/// The behavior doesn't listen for any event if this is null or empty. The default is <c>Loaded</c>.
		/// </remarks>
		winrt::hstring EventName() const;
		void EventName(winrt::hstring const& value);

		/// <summary>
		/// Gets or sets the source object from which this behavior listens for events.
		/// If <seealso cref="SourceObject"/> is not set, the source will default to <seealso cref="Behavior.AssociatedObject"/>. This is a dependency property.
		/// </summary>
		winrt::IInspectable SourceObject() const;
		void SourceObject(winrt::IInspectable const& value);

		/// <summary>
		/// Called after the behavior is attached to the <see cref="Behavior.AssociatedObject"/>.
		/// </summary>
		void OnAttached();

		/// <summary>
		/// Called when the behavior is being detached from its <see cref="Behavior.AssociatedObject"/>.
		/// </summary>
		void OnDetaching();


	private:
		void SetResolvedSource(winrt::IInspectable const& newSource);
		winrt::IInspectable ComputeResolvedSource();
		void RegisterEvent(winrt::IInspectable const& source, winrt::hstring const& eventName);
		void UnregisterEvent(winrt::IInspectable const& source, winrt::hstring const& eventName);
		void OnEvent(winrt::IInspectable const& sender, winrt::IInspectable const& eventArgs);

		static void OnSourceObjectChanged(winrt::DependencyObject const& dependencyObject, winrt::DependencyPropertyChangedEventArgs const& args);
		static void OnEventNameChanged(winrt::DependencyObject const& dependencyObject, winrt::DependencyPropertyChangedEventArgs const& args);

		winrt::IInspectable _resolvedSource{ nullptr };
		winrt::event_token _registeredToken;
		winrt::event_token _loadedToken;
		bool _isLoadedEventRegistered{ false };
		winrt::hstring _currentEventName;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct EventTriggerBehavior : EventTriggerBehaviorT<EventTriggerBehavior, implementation::EventTriggerBehavior>
	{
		EventTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
