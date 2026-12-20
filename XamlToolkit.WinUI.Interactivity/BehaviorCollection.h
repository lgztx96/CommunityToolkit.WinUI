#pragma once

#include "BehaviorCollection.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <vector>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation::Collections;
}

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// Represents a collection of IBehaviors with a shared <see cref="AssociatedObject"/>.
	/// </summary>
	struct BehaviorCollection : ReferenceTracker<BehaviorCollection, BehaviorCollectionT>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="BehaviorCollection"/> class.
		/// </summary>
		BehaviorCollection();

		/// <summary>
		/// Cleans up the <see cref="BehaviorCollection"/> and detaches all behaviors.
		/// </summary>
		~BehaviorCollection();

		/// <summary>
		/// Gets the <see cref="DependencyObject"/> to which the <see cref="BehaviorCollection"/> is attached, or null while it is detached.
		/// </summary>
		winrt::DependencyObject AssociatedObject() const noexcept;

		/// <summary>
		/// Attaches the collection of behaviors to the specified <see cref="DependencyObject"/>.
		/// </summary>
		/// <param name="associatedObject">The <see cref="DependencyObject"/> to which to attach.</param>
		/// <remarks>
		/// If a behavior throws, the exception propagates and the remaining behaviors are not attached.
		/// </remarks>
		/// <exception cref="InvalidOperationException">
		/// The <see cref="BehaviorCollection"/> is already attached to a different <see cref="DependencyObject"/>.
		/// </exception>
		void Attach(winrt::DependencyObject const& associatedObject);

		/// <summary>
		/// Detaches the collection of behaviors from the <see cref="AssociatedObject"/>.
		/// </summary>
		/// <remarks>
		/// If a behavior throws, the exception propagates, the remaining behaviors are not detached and the collection stays attached.
		/// Calling this method from a behavior while the collection is already being detached has no effect.
		/// </remarks>
		void Detach();

	private:
		enum class ValidationError
		{
			None,
			NotBehavior,
			Duplicate
		};

		/// <summary>
		/// Keeps the mirror of the collection in sync with the changes, and attaches or detaches the behaviors accordingly.
		/// </summary>
		/// <param name="sender">The collection that changed.</param>
		/// <param name="eventArgs">The description of the change.</param>
		void OnVectorChanged(
			winrt::IObservableVector<winrt::DependencyObject> const& sender,
			winrt::IVectorChangedEventArgs const& eventArgs);

		/// <summary>
		/// Attaches a behavior to the <see cref="AssociatedObject"/>, if the collection is attached and not detaching.
		/// </summary>
		/// <param name="item">The behavior to attach.</param>
		void AttachBehavior(winrt::DependencyObject const& item);

		/// <summary>
		/// Detaches a behavior, if it is attached.
		/// </summary>
		/// <param name="behavior">The behavior to detach.</param>
		static void DetachBehavior(winrt::XamlToolkit::WinUI::Interactivity::IBehavior const& behavior);

		/// <summary>
		/// Detaches all the behaviors in the collection, iterating over a snapshot as the hooks can modify the collection.
		/// </summary>
		void DetachSnapshot();

		/// <summary>
		/// Handles a reset of the collection (such as <c>Clear</c>): detaches the old behaviors and attaches the new ones.
		/// </summary>
		void ResetItems();

		/// <summary>
		/// Gets a vector with a copy of the mirror, to iterate over while the hooks of the behaviors modify the collection.
		/// </summary>
		/// <returns>The snapshot, which has to be given back with <see cref="ReturnSnapshot"/> when done.</returns>
		/// <remarks>
		/// The snapshots are reused to not allocate on every attach and detach. A thread-local vector is enough as
		/// the behaviors are on the UI thread, and a nested call allocates its own vector.
		/// </remarks>
		std::vector<winrt::DependencyObject> RentSnapshot();

		/// <summary>
		/// Clears a snapshot and makes it available for reuse.
		/// </summary>
		/// <param name="snapshot">The snapshot to give back.</param>
		static void ReturnSnapshot(std::vector<winrt::DependencyObject>& snapshot);

		/// <summary>
		/// Checks whether an item can be added to the collection.
		/// </summary>
		/// <param name="item">The item to validate.</param>
		/// <param name="existingItems">The items already in the collection, to detect duplicates.</param>
		/// <returns>The validation error to throw if the item is not valid, or None otherwise.</returns>
		static ValidationError GetValidationError(
			winrt::DependencyObject const& item,
			std::vector<winrt::DependencyObject> const& existingItems);

		/// <summary>
		/// Throws the exception for the specified validation error.
		/// </summary>
		/// <param name="error">The validation error to throw.</param>
		static void ThrowValidationError(ValidationError error);

		// After a VectorChanged event we need to compare the current state of the collection
		// with the old collection so that we can call Detach on all removed items. This mirror is
		// always updated before any behavior hook runs, as a hook can modify the collection. An item
		// that was rejected (and so is never attached) is a null entry, to keep the indices aligned.
		std::vector<winrt::DependencyObject> _oldCollection;

		winrt::weak_ref<winrt::DependencyObject> _associatedObject{ nullptr };

		// Set while detaching, so that a behavior added by a hook isn't attached to an object the collection is leaving,
		// and so that a hook detaching the collection again is ignored
		bool _isDetaching{ false };
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct BehaviorCollection : BehaviorCollectionT<BehaviorCollection, implementation::BehaviorCollection>
	{
	};
}
