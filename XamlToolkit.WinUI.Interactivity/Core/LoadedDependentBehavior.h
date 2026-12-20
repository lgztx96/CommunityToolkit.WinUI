#pragma once

#include "../Behavior.h"
#include "ElementLoadState.h"
#include "ResourceHelper.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A base class for behaviors that can only do their work while their <see cref="Behavior.AssociatedObject"/> is loaded, because they
	/// need its ancestors, its composition visuals or its size. Override <see cref="OnAssociatedObjectLoaded"/> to get them ready and
	/// <see cref="OnAssociatedObjectUnloaded"/> to release them.
	/// </summary>
	/// <typeparam name="T">The type of the object to attach to.</typeparam>
	/// <remarks>
	/// <para>
	/// A behavior declared in markup is attached while the page is parsed, before its element is in the visual tree, so
	/// <see cref="Behavior.OnAttached"/> can't use any of that. This class takes care of the <c>Loaded</c> and <c>Unloaded</c> events of the element,
	/// including the cases that can't be handled with just those two events: an element that is already loaded when the behavior is attached
	/// (so <c>Loaded</c> won't be raised for it), or an <c>Unloaded</c> event that is raised for an element that was added back to the tree in the meantime.
	/// </para>
	/// <para>
	/// The two hooks are always paired: each call to <see cref="OnAssociatedObjectLoaded"/> is matched by exactly one call to
	/// <see cref="OnAssociatedObjectUnloaded"/>, before the next call to <see cref="OnAssociatedObjectLoaded"/> and at the latest when the behavior is
	/// detached while its element is loaded, and the second one is never called without the first. <see cref="Behavior.AssociatedObject"/> is not
	/// null in either of them. The exceptions that the hooks throw propagate to the caller (the event or <c>Attach</c>/<c>Detach</c>)
	/// after the state of the behavior has been updated, so they don't break the pairing: a hook that throws still counts as called.
	/// </para>
	/// <para>
	/// <see cref="Behavior.OnAttached"/> and <see cref="Behavior.OnDetaching"/> are sealed, so that this logic can't be bypassed. Set up what doesn't
	/// need the element to be loaded in the constructor or in the property change callbacks, and release what is set up in
	/// <see cref="OnAssociatedObjectLoaded"/> in <see cref="OnAssociatedObjectUnloaded"/>, which also runs when the behavior is detached.
	/// </para>
	/// <para>
	/// When the behavior is in the <see cref="Interaction.BehaviorsProperty"/> collection of its element, an actual unload also detaches the
	/// collection, so <see cref="OnAssociatedObjectUnloaded"/> is called because of that and the behavior is attached again (so
	/// <see cref="OnAssociatedObjectLoaded"/> is called again) when the element is loaded again.
	/// If the element is removed from the tree and added back in the same tick, the hooks are called again in order, so that whatever the behavior
	/// cached from the tree is up to date.
	/// </para>
	/// </remarks>
	template <typename T>
	struct LoadedDependentBehavior : Behavior
	{
		/// <summary>
		/// Gets the object to which this behavior is attached.
		/// </summary>
		T AssociatedObject() const noexcept
		{
			return Behavior::AssociatedObject().template try_as<T>();
		}

	protected:
		/// <summary>
		/// Called when the <see cref="Behavior.AssociatedObject"/> is loaded: when the behavior is attached to an element that is
		/// already loaded (before <see cref="Behavior.Attach"/> returns), or when the element raises <c>Loaded</c> after the behavior was attached.
		/// </summary>
		/// <remarks>
		/// <see cref="OnAssociatedObjectUnloaded"/> is always called before this method is called again. A hook that detaches
		/// the behavior gets <see cref="OnAssociatedObjectUnloaded"/> called by that call to <see cref="Behavior.Detach"/> (the behavior can't be attached
		/// again from <see cref="OnAssociatedObjectUnloaded"/> while it is detaching).
		/// </remarks>
		virtual void OnAssociatedObjectLoaded()
		{
		}

		/// <summary>
		/// Called when the <see cref="Behavior.AssociatedObject"/> is unloaded, or when the behavior is detached while it was
		/// loaded. It is only called after <see cref="OnAssociatedObjectLoaded"/>, and exactly once for each call to it.
		/// </summary>
		/// <remarks>
		/// When called because the behavior is detaching, <see cref="Behavior.AssociatedObject"/> is still set (<see cref="Behavior.Detach"/> clears it
		/// afterwards), and if this method throws the exception propagates from <see cref="Behavior.Detach"/>
		/// with <see cref="Behavior.AssociatedObject"/> still set but the behavior already unsubscribed from the element.
		/// </remarks>
		virtual void OnAssociatedObjectUnloaded()
		{
		}

		/// <summary>
		/// Called after the behavior is attached to the <see cref="Behavior.AssociatedObject"/>. Not overridable: use
		/// <see cref="OnAssociatedObjectLoaded"/> and <see cref="OnAssociatedObjectUnloaded"/>.
		/// </summary>
		void OnAttached() final override
		{
			// This validates the type of the associated object. If it throws, the events are not subscribed, so nothing has to be undone
			const auto associatedObject = Behavior::AssociatedObject();
			const auto source = associatedObject ? associatedObject.template try_as<T>() : T{ nullptr };
			const auto element = associatedObject ? associatedObject.template try_as<winrt::FrameworkElement>() : winrt::FrameworkElement{ nullptr };

			if (!source || !element)
			{
				const auto actualType = associatedObject ? winrt::get_class_name(associatedObject) : winrt::hstring{ L"null" };
				const auto expectedType = winrt::name_of<T>();
				const auto message = ResourceHelper::Format(
					ResourceHelper::InvalidAssociatedObjectExceptionMessage(),
					actualType,
					expectedType);
				throw winrt::hresult_error(E_FAIL, message);
			}

			// The events are subscribed before the hook can run, so that a hook that detaches the behavior unsubscribes them
			// (otherwise they would be left on an element that the behavior is not attached to anymore)
			_loadedToken = element.Loaded({ this, &LoadedDependentBehavior::OnElementLoaded });
			_unloadedToken = element.Unloaded({ this, &LoadedDependentBehavior::OnElementUnloaded });

			if (ElementLoadState::HasRaisedLoaded(element))
			{
				_isLoaded = true;
				OnAssociatedObjectLoaded();
			}
		}

		/// <summary>
		/// Called when the behavior is being detached from the <see cref="Behavior.AssociatedObject"/>. Not overridable: use
		/// <see cref="OnAssociatedObjectUnloaded"/>.
		/// </summary>
		void OnDetaching() final override
		{
			// This is null if the type of the object was invalid, in which case nothing was subscribed or reported
			const auto associatedObject = Behavior::AssociatedObject();
			const auto element = associatedObject ? associatedObject.template try_as<winrt::FrameworkElement>() : winrt::FrameworkElement{ nullptr };

			if (element)
			{
				if (_loadedToken)
				{
					element.Loaded(_loadedToken);
					_loadedToken = {};
				}

				if (_unloadedToken)
				{
					element.Unloaded(_unloadedToken);
					_unloadedToken = {};
				}

				if (_isLoaded)
				{
					_isLoaded = false;
					OnAssociatedObjectUnloaded();
				}
			}
		}

	private:
		bool IsAssociatedObject(winrt::Windows::Foundation::IInspectable const& sender) const
		{
			const auto associatedObject = Behavior::AssociatedObject();
			const auto senderObject = sender.try_as<winrt::DependencyObject>();
			return associatedObject && senderObject && senderObject == associatedObject;
		}

		// The events are raised from a snapshot of their handlers, so the handlers can still run after being unsubscribed (when something else
		// detaches the behavior during the same event). The sender is checked, as the behavior might have been detached or attached to another element.
		void OnElementLoaded(
			winrt::Windows::Foundation::IInspectable const& sender,
			[[maybe_unused]] winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
		{
			if (!IsAssociatedObject(sender))
			{
				return;
			}

			if (_isLoaded)
			{
				// The element was removed and added back to the tree in the same tick, so what the behavior got from the tree might have changed
				_isLoaded = false;
				OnAssociatedObjectUnloaded();

				// The hook might have detached the behavior, or detached and attached it again, which already reported the element as loaded
				if (_isLoaded || !IsAssociatedObject(sender))
				{
					return;
				}
			}

			_isLoaded = true;
			OnAssociatedObjectLoaded();
		}

		void OnElementUnloaded(
			winrt::Windows::Foundation::IInspectable const& sender,
			[[maybe_unused]] winrt::Microsoft::UI::Xaml::RoutedEventArgs const& e)
		{
			// Besides the stale events (see above), this ignores the events that have no matching Loaded: the Unloaded event of an element is raised
			// after the behavior was detached by Interaction in the same event (the hook was already called), and for an element that was added to a
			// Popup and removed in the same tick (it was never reported as loaded).
			if (!_isLoaded || !IsAssociatedObject(sender))
			{
				return;
			}

			// The event is raised asynchronously, so the element can be in the tree again by now (and, unless the platform can't tell,
			// that is the actual state: see ElementLoadState)
			if (const auto associatedObject = Behavior::AssociatedObject())
			{
				if (const auto element = associatedObject.template try_as<winrt::FrameworkElement>(); element && ElementLoadState::IsConfirmedLoaded(element))
				{
					return;
				}
			}

			_isLoaded = false;
			OnAssociatedObjectUnloaded();
		}

		bool _isLoaded{ false };
		winrt::event_token _loadedToken{};
		winrt::event_token _unloadedToken{};
	};
}
