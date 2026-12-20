#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "EventTriggerBehavior.h"
#include "../ElementLoadState.h"
#include "../EventManager.h"
#include "../../ActionCollection.h"
#include "../../Interaction.h"
#if __has_include("EventTriggerBehavior.g.cpp")
#include "EventTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	EventTriggerBehavior::EventTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	EventTriggerBehavior::~EventTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty EventTriggerBehavior::EventNameProperty{ nullptr };

	GlobalDependencyProperty EventTriggerBehavior::SourceObjectProperty{ nullptr };

	winrt::hstring EventTriggerBehavior::EventName() const
	{
		return winrt::unbox_value<winrt::hstring>(GetValue(EventNameProperty()));
	}

	void EventTriggerBehavior::EventName(winrt::hstring const& value)
	{
		SetValue(EventNameProperty(), winrt::box_value(value));
	}

	winrt::IInspectable EventTriggerBehavior::SourceObject() const
	{
		return GetValue(SourceObjectProperty());
	}

	void EventTriggerBehavior::SourceObject(winrt::IInspectable const& value)
	{
		SetValue(SourceObjectProperty(), value);
	}

	void EventTriggerBehavior::OnAttached()
	{
		_currentEventName = EventName();
		SetResolvedSource(ComputeResolvedSource());
	}

	void EventTriggerBehavior::OnDetaching()
	{
		SetResolvedSource(nullptr);
	}

	void EventTriggerBehavior::SetResolvedSource(winrt::IInspectable const& newSource)
	{
		if (AssociatedObject() == nullptr || _resolvedSource == newSource)
		{
			return;
		}

		if (_resolvedSource)
		{
			UnregisterEvent(_resolvedSource, _currentEventName);
		}

		_resolvedSource = newSource;

		if (newSource)
		{
			RegisterEvent(newSource, _currentEventName);
		}
	}

	winrt::IInspectable EventTriggerBehavior::ComputeResolvedSource()
	{
		// If the SourceObject property is set at all, we want to use it. It is possible that it is data
		// bound and bindings haven't been evaluated yet. Plus, this makes the API more predictable.
		if (ReadLocalValue(EventTriggerBehavior::SourceObjectProperty()) != winrt::DependencyProperty::UnsetValue())
		{
			return SourceObject();
		}

		return AssociatedObject();
	}

	void EventTriggerBehavior::RegisterEvent(winrt::IInspectable const& source, winrt::hstring const& eventName)
	{
		if (eventName.empty())
		{
			return;
		}

		if (eventName != L"Loaded")
		{
			_registeredToken = EventManager::Register(eventName, source, [this](winrt::IInspectable const& eventArgs)
			{ OnEvent(_resolvedSource, eventArgs); });
		}
		else if (!_isLoadedEventRegistered)
		{
			const auto element = source.try_as<winrt::FrameworkElement>();
			if (element && !ElementLoadState::HasRaisedLoaded(element))
			{
				_isLoadedEventRegistered = true;
				_loadedToken = element.Loaded({ this, &EventTriggerBehavior::OnEvent });
			}
		}
	}

	void EventTriggerBehavior::UnregisterEvent(winrt::IInspectable const& source, winrt::hstring const& eventName)
	{
		if (eventName.empty())
		{
			return;
		}

		if (eventName != L"Loaded")
		{
			if (_registeredToken)
			{
				EventManager::Unregister(eventName, source, _registeredToken);
				_registeredToken = { 0 };
			}
		}
		else if (_isLoadedEventRegistered)
		{
			_isLoadedEventRegistered = false;
			if (const auto element = source.try_as<winrt::FrameworkElement>())
			{
				element.Loaded(_loadedToken);
			}
		}
	}

	void EventTriggerBehavior::OnEvent([[maybe_unused]] winrt::IInspectable const& sender, winrt::IInspectable const& eventArgs)
	{
		Interaction::ExecuteActions(_resolvedSource, Actions(), eventArgs);
	}

	void EventTriggerBehavior::OnSourceObjectChanged(winrt::DependencyObject const& dependencyObject, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& args)
	{
		const auto behavior = winrt::get_self<EventTriggerBehavior>(dependencyObject.as<class_type>());
		behavior->SetResolvedSource(behavior->ComputeResolvedSource());
	}

	void EventTriggerBehavior::OnEventNameChanged(winrt::DependencyObject const& dependencyObject, winrt::DependencyPropertyChangedEventArgs const& args)
	{
		const auto behavior = winrt::get_self<EventTriggerBehavior>(dependencyObject.as<class_type>());
		const auto source = behavior->_resolvedSource;
		if (!behavior->AssociatedObject() || !source)
		{
			return;
		}

		const auto oldEventName = winrt::unbox_value_or<winrt::hstring>(args.OldValue(), L"");
		const auto newEventName = winrt::unbox_value_or<winrt::hstring>(args.NewValue(), L"");

		behavior->_currentEventName = newEventName;
		behavior->UnregisterEvent(source, oldEventName);
		behavior->RegisterEvent(source, newEventName);
	}
}
