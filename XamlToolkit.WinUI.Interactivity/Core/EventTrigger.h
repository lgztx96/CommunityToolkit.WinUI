#pragma once

#include "../Trigger.h"
#include "../ActionCollection.h"
#include "../Interaction.h"
#include "ResourceHelper.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A base class for triggers that execute their actions when an event of the object they are attached to is raised.
	/// </summary>
	/// <typeparam name="TSource">The type of the object to attach to, which declares the event.</typeparam>
	/// <remarks>
	/// <para>
	/// Unlike <see cref="EventTriggerBehavior"/>, which finds the event by its name at runtime, a derived type subscribes to a specific event
	/// in <see cref="RegisterEvent"/>, so it is safe with trimming and Native AOT. To support an event that none of the built-in triggers
	/// covers, derive from this type, subscribe <see cref="OnEvent"/> to the event in <see cref="RegisterEvent"/> and unsubscribe it in <see cref="UnregisterEvent"/>.
	/// </para>
	/// <para>
	/// <see cref="RegisterEvent"/> is called at most once each time the trigger is attached, with the object it is attached to, and
	/// <see cref="UnregisterEvent"/> is called exactly once for each call to <see cref="RegisterEvent"/> that returned, with the same object (never
	/// null). <see cref="UnregisterEvent"/> is not called if the trigger was never attached, if the type of the object is not
	/// <typeparamref name="TSource"/> or if <see cref="RegisterEvent"/> threw, so implementations don't need any defensive logic to unsubscribe.
	/// These two methods are the only abstract members of this type, and no more will ever be added.
	/// </para>
	/// </remarks>
	template <typename TSource>
	struct EventTrigger : Trigger
	{
		void OnAttached() override
		{
			const auto associatedObject = AssociatedObject();
			const auto source = associatedObject ? associatedObject.template try_as<TSource>() : TSource{ nullptr };

			if (!source)
			{
				const auto actualType = associatedObject ? winrt::get_class_name(associatedObject) : winrt::hstring{ L"null" };
				const auto expectedType = winrt::name_of<TSource>();
				const auto message = ResourceHelper::Format(
					ResourceHelper::InvalidAssociatedObjectExceptionMessage(),
					actualType,
					expectedType);
				throw winrt::hresult_error(E_FAIL, message);
			}

			RegisterEvent(source);

			// RegisterEvent can run the actions (see LoadedTriggerBehavior), which can detach this trigger, or detach it and attach
			// it again, before it returns. In that case OnDetaching had nothing to unregister yet, and the registration just made
			// is stale, so it is undone here instead of being tracked. The other registration (if any) is the one being tracked.
			const auto currentAssociatedObject = AssociatedObject();
			if (!_registeredSource && currentAssociatedObject && currentAssociatedObject.template try_as<TSource>() == source)
			{
				_registeredSource = source;
			}
			else
			{
				UnregisterEvent(source);
			}
		}

		void OnDetaching() override
		{
			const auto source = _registeredSource;

			if (source)
			{
				_registeredSource = nullptr;
				UnregisterEvent(source);
			}
		}

	protected:
		/// <summary>
		/// Subscribes to the event of an object, so that <see cref="OnEvent"/> is called when it is raised.
		/// </summary>
		/// <param name="source">The object the trigger is attached to, which is never null.</param>
		virtual void RegisterEvent(TSource const& source) = 0;

		/// <summary>
		/// Unsubscribes from the event that <see cref="RegisterEvent"/> subscribed to.
		/// </summary>
		/// <param name="source">The object <see cref="RegisterEvent"/> was called with, which is never null.</param>
		virtual void UnregisterEvent(TSource const& source) = 0;

		/// <summary>
		/// Executes the actions of the trigger. This is meant to be the handler of the event that <see cref="RegisterEvent"/> subscribes to.
		/// </summary>
		/// <param name="sender">The object that raised the event, which is passed to the actions.</param>
		/// <param name="args">The data of the event, which is passed to the actions as the parameter.</param>
		/// <remarks>
		/// The sender of the event is used and not <see cref="Behavior.AssociatedObject"/>, as the latter is null by the time
		/// a trigger is detached because the element it is attached to was unloaded.
		/// </remarks>
		void OnEvent(winrt::Windows::Foundation::IInspectable const& sender, winrt::Windows::Foundation::IInspectable const& args)
		{
			Interaction::ExecuteActions(sender, Actions(), args);
		}

		winrt::event_token _eventToken{};

	private:
		// The object RegisterEvent succeeded for, which UnregisterEvent has to be called with exactly once
		TSource _registeredSource{ nullptr };
	};
}
