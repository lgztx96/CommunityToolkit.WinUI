#include "pch.h"
#include "winrt_module_imports.h"
#include "BehaviorCollection.h"
#if __has_include("BehaviorCollection.g.cpp")
#include "BehaviorCollection.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <optional>
#endif

#include "Core/ResourceHelper.h"

namespace
{
	// A reusable vector for the snapshots used to iterate over the behaviors while their hooks
	// modify the collection, so that attaching and detaching doesn't allocate on every call.
	// It is thread-local as the behaviors are on the UI thread (there is one per window).
	// An empty optional means there is no cached snapshot available, including while one is checked out.
	thread_local std::optional<std::vector<winrt::DependencyObject>> s_snapshotCache;

	bool Contains(
		std::vector<winrt::DependencyObject> const& items,
		winrt::DependencyObject const& item)
	{
		return std::find(items.begin(), items.end(), item) != items.end();
	}
}

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	BehaviorCollection::BehaviorCollection()
	{
		VectorChanged({ this, &BehaviorCollection::OnVectorChanged });
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BehaviorCollection::~BehaviorCollection()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
		Detach();
	}

	winrt::DependencyObject BehaviorCollection::AssociatedObject() const noexcept
	{
		if (const auto strongRef = _associatedObject.get())
		{
			return strongRef;
		}

		return nullptr;
	}

	void BehaviorCollection::Attach(winrt::DependencyObject const& associatedObject)
	{
		// Already attached to this object
		if (associatedObject == AssociatedObject())
		{
			return;
		}

		// Behaviors are not attached in the designer
		if (winrt::Windows::ApplicationModel::DesignMode::DesignModeEnabled())
		{
			return;
		}

		// Attached to a different object
		if (_associatedObject)
		{
			throw winrt::hresult_error(E_FAIL, ResourceHelper::CannotAttachBehaviorMultipleTimesExceptionMessage());
		}

		WINRT_ASSERT(associatedObject);
		_associatedObject = associatedObject;

		// Nothing to attach in an empty collection
		if (_oldCollection.empty())
		{
			return;
		}

		// A single behavior is the common case, and a hook can't invalidate any other item, so skip the snapshot
		if (_oldCollection.size() == 1)
		{
			if (_oldCollection[0])
			{
				AttachBehavior(_oldCollection[0]);
			}

			return;
		}

		// The behaviors can modify the collection from their hooks, so iterate over a snapshot
		auto snapshot = RentSnapshot();
		auto returnSnapshot = wil::scope_exit([&]
		{
			BehaviorCollection::ReturnSnapshot(snapshot);
		});

		for (const auto& item : snapshot)
		{
			// Skip the nulls of rejected items, and the behaviors a hook removed before they were attached
			if (item && Contains(_oldCollection, item))
			{
				AttachBehavior(item);
			}
		}
	}

	void BehaviorCollection::Detach()
	{
		// A hook can end up detaching the collection again (for example by removing it from its element).
		// That has to be ignored, as the outer call is detaching the behaviors and then clears AssociatedObject.
		if (_isDetaching)
		{
			return;
		}

		// Keep AssociatedObject set for the hooks, but stop behaviors added by a hook from being attached
		_isDetaching = true;

		try
		{
			// Same shortcuts as in Attach
			if (_oldCollection.size() == 1)
			{
				if (_oldCollection[0])
				{
					DetachBehavior(_oldCollection[0].as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>());
				}
			}
			else if (_oldCollection.size() > 1)
			{
				DetachSnapshot();
			}
		}
		catch (...)
		{
			_isDetaching = false;
			throw;
		}

		_isDetaching = false;
		_associatedObject = nullptr;
	}

	void BehaviorCollection::DetachSnapshot()
	{
		auto snapshot = RentSnapshot();
		auto returnSnapshot = wil::scope_exit([&]
		{
			BehaviorCollection::ReturnSnapshot(snapshot);
		});

		for (const auto& item : snapshot)
		{
			// Skip the nulls of rejected items, and the behaviors a hook removed (which detached them)
			if (item && Contains(_oldCollection, item))
			{
				DetachBehavior(item.as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>());
			}
		}
	}

	void BehaviorCollection::OnVectorChanged(
		[[maybe_unused]] winrt::IObservableVector<winrt::DependencyObject> const& sender,
		winrt::IVectorChangedEventArgs const& eventArgs)
	{
		const auto collectionChange = eventArgs.CollectionChange();

		// The mirror has to be updated before any behavior hook runs, as the nested events of a hook are mapped through it
		switch (collectionChange)
		{
		// A reset (such as a Clear) rebuilds the whole mirror
		case winrt::CollectionChange::Reset:
			ResetItems();
			break;

		// A new item: validate it, add it to the mirror (or a null if rejected) and attach it
		case winrt::CollectionChange::ItemInserted:
		{
			const auto eventIndex = eventArgs.Index();
			const auto insertedItem = GetAt(eventIndex);
			const auto insertError = GetValidationError(insertedItem, _oldCollection);

			// A null placeholder for a rejected item keeps the mirror indices aligned with the collection
			_oldCollection.insert(
				_oldCollection.begin() + static_cast<std::ptrdiff_t>(eventIndex),
				insertError == ValidationError::None ? insertedItem : winrt::DependencyObject{ nullptr });

			if (insertError != ValidationError::None)
			{
				ThrowValidationError(insertError);
			}

			AttachBehavior(insertedItem);
			break;
		}

		// A replaced item: validate the new one, swap it in the mirror, then detach the old one and attach the new one
		case winrt::CollectionChange::ItemChanged:
		{
			const auto eventIndex = eventArgs.Index();
			const auto newItem = GetAt(eventIndex);
			const auto oldItem = _oldCollection[eventIndex];
			const auto changeError = GetValidationError(newItem, _oldCollection);

			_oldCollection[eventIndex] = changeError == ValidationError::None ? newItem : winrt::DependencyObject{ nullptr };

			// The old item is gone from the collection either way, so it is always detached
			if (oldItem)
			{
				DetachBehavior(oldItem.as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>());
			}

			if (changeError != ValidationError::None)
			{
				ThrowValidationError(changeError);
			}

			// The hook of the old behavior might have removed the new one
			if (Contains(_oldCollection, newItem))
			{
				AttachBehavior(newItem);
			}

			break;
		}

		// A removed item: look it up in the mirror (the collection no longer has it), drop it and detach it
		case winrt::CollectionChange::ItemRemoved:
		{
			const auto eventIndex = eventArgs.Index();
			const auto removedItem = _oldCollection[eventIndex];
			_oldCollection.erase(_oldCollection.begin() + static_cast<std::ptrdiff_t>(eventIndex));

			if (removedItem)
			{
				DetachBehavior(removedItem.as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>());
			}

			break;
		}

		default:
			WINRT_ASSERT(false);
			break;
		}
	}

	void BehaviorCollection::ResetItems()
	{
		const auto count = Size();

		// Nothing to do when clearing an empty collection, as the mirror already matches it
		if (_oldCollection.empty() && count == 0)
		{
			return;
		}

		// The old behaviors, to detach after the mirror has been rebuilt
		auto oldItems = RentSnapshot();
		auto returnOldItems = wil::scope_exit([&]
		{
			BehaviorCollection::ReturnSnapshot(oldItems);
		});
		auto error = ValidationError::None;
		std::vector<winrt::DependencyObject> newItems;

		// Rebuild the mirror from the collection first, validating each item and without running any hook
		_oldCollection.clear();

		for (uint32_t i = 0; i < count; ++i)
		{
			const auto item = GetAt(i);
			const auto itemError = GetValidationError(item, _oldCollection);

			// Rejected items get a null placeholder, and the first error is thrown at the end
			_oldCollection.push_back(itemError == ValidationError::None ? item : winrt::DependencyObject{ nullptr });

			if (error == ValidationError::None && itemError != ValidationError::None)
			{
				error = itemError;
			}
		}

		// Taken before the hooks run, so that the behaviors they add are not attached twice. A Clear has
		// nothing to attach, unless a hook adds items, which are attached by the insert itself. This is a plain
		// allocation, as a reset that keeps items is rare (only IVector.ReplaceAll can do it) and not worth a second cache.
		if (!_oldCollection.empty())
		{
			newItems = _oldCollection;
		}

		// Detach the old behaviors, skipping the nulls of rejected items and the ones that are still in the
		// collection (kept by the reset, or added again by a hook, so they are still attached)
		for (const auto& oldItem : oldItems)
		{
			if (oldItem && !Contains(_oldCollection, oldItem))
			{
				DetachBehavior(oldItem.as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>());
			}
		}

		// Attach the new behaviors, unless a detach hook removed them
		for (const auto& newItem : newItems)
		{
			if (newItem && Contains(_oldCollection, newItem))
			{
				AttachBehavior(newItem);
			}
		}

		if (error != ValidationError::None)
		{
			returnOldItems.reset();
			ThrowValidationError(error);
		}
	}

	std::vector<winrt::DependencyObject> BehaviorCollection::RentSnapshot()
	{
		std::vector<winrt::DependencyObject> snapshot;

		if (s_snapshotCache)
		{
			snapshot = std::move(*s_snapshotCache);
			s_snapshotCache.reset();
		}

		snapshot.insert(snapshot.end(), _oldCollection.begin(), _oldCollection.end());
		return snapshot;
	}

	void BehaviorCollection::ReturnSnapshot(std::vector<winrt::DependencyObject>& snapshot)
	{
		snapshot.clear();
		s_snapshotCache = std::move(snapshot);
	}

	void BehaviorCollection::AttachBehavior(winrt::DependencyObject const& item)
	{
		const auto behavior = item.as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>();
		const auto associatedObject = AssociatedObject();

		// Nothing to attach to when the collection isn't attached, a hook detached it, or it is being detached.
		// A behavior a hook already attached to this object (for example by adding it again) is skipped too.
		if (associatedObject && !_isDetaching && behavior.AssociatedObject() != associatedObject)
		{
			behavior.Attach(associatedObject);
		}
	}

	void BehaviorCollection::DetachBehavior(winrt::XamlToolkit::WinUI::Interactivity::IBehavior const& behavior)
	{
		// A behavior can already be detached, for example if a hook of another behavior removed it
		if (behavior.AssociatedObject())
		{
			behavior.Detach();
		}
	}

	BehaviorCollection::ValidationError BehaviorCollection::GetValidationError(
		winrt::DependencyObject const& item,
		std::vector<winrt::DependencyObject> const& existingItems)
	{
		if (!item || !item.try_as<winrt::XamlToolkit::WinUI::Interactivity::IBehavior>())
		{
			return ValidationError::NotBehavior;
		}

		if (Contains(existingItems, item))
		{
			return ValidationError::Duplicate;
		}

		return ValidationError::None;
	}

	void BehaviorCollection::ThrowValidationError(ValidationError error)
	{
		if (error == ValidationError::NotBehavior)
		{
			throw winrt::hresult_error(E_FAIL, ResourceHelper::NonBehaviorAddedToBehaviorCollectionExceptionMessage());
		}

		if (error == ValidationError::Duplicate)
		{
			throw winrt::hresult_error(E_FAIL, ResourceHelper::DuplicateBehaviorInCollectionExceptionMessage());
		}
	}
}
