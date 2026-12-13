#include "pch.h"
#include "winrt_module_imports.h"
#include "Interaction.h"
#if __has_include("Interaction.g.cpp")
#include "Interaction.g.cpp"
#endif

#include "ActionCollection.h"
#include "BehaviorCollection.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	const wil::single_threaded_property<winrt::DependencyProperty> Interaction::BehaviorsProperty =
		winrt::DependencyProperty::RegisterAttached(
			L"Behaviors",
			winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>(),
			winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::Interaction>(),
			winrt::PropertyMetadata(nullptr, &Interaction::OnBehaviorsChanged));

	const wil::single_threaded_property<winrt::DependencyProperty> Interaction::BehaviorTrackerProperty =
		winrt::DependencyProperty::RegisterAttached(
			L"BehaviorTracker",
			winrt::xaml_typename<winrt::IInspectable>(),
			winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::Interaction>(),
			winrt::PropertyMetadata(nullptr));

	winrt::com_ptr<BehaviorTracker> Interaction::GetBehaviorTracker(winrt::FrameworkElement const& element)
	{
		const auto value = element.GetValue(BehaviorTrackerProperty());
		if (!value)
		{
			const auto tracker = winrt::make_self<BehaviorTracker>();
			element.SetValue(BehaviorTrackerProperty(), *tracker);
			return tracker;
		}

		return winrt::get_self<BehaviorTracker>(value)->get_strong();
	}

	winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection Interaction::GetBehaviors(winrt::DependencyObject const& obj)
	{
		if (!obj)
		{
			throw winrt::hresult_invalid_argument(L"obj");
		}

		auto behaviors = obj.GetValue(BehaviorsProperty()).try_as<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>();
		if (!behaviors)
		{
			// The Loaded and Unloaded handlers are registered when the property changes
			behaviors = winrt::make<winrt::XamlToolkit::WinUI::Interactivity::implementation::BehaviorCollection>();
			obj.SetValue(BehaviorsProperty(), behaviors);
		}

		return behaviors;
	}

	void Interaction::SetBehaviors(
		winrt::DependencyObject const& obj,
		winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection const& value)
	{
		if (!obj)
		{
			throw winrt::hresult_invalid_argument(L"obj");
		}

		obj.SetValue(BehaviorsProperty(), value);
	}

	winrt::IIterable<winrt::IInspectable> Interaction::ExecuteActions(
		winrt::IInspectable const& sender,
		winrt::XamlToolkit::WinUI::Interactivity::ActionCollection const& actions,
		winrt::IInspectable const& parameter)
	{
		if (!actions || winrt::Windows::ApplicationModel::DesignMode::DesignModeEnabled())
		{
			return winrt::single_threaded_vector<winrt::IInspectable>();
		}

		std::vector<winrt::IInspectable> results;
		for (const auto& dependencyObject : actions)
		{
			const auto action = dependencyObject.as<winrt::XamlToolkit::WinUI::Interactivity::IAction>();
			results.emplace_back(action.Execute(sender, parameter));
		}

		return winrt::single_threaded_vector(std::move(results));
	}

	void Interaction::OnBehaviorsChanged(
		winrt::DependencyObject const& sender,
		winrt::DependencyPropertyChangedEventArgs const& args)
	{
		const auto oldCollection = args.OldValue().try_as<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>();
		const auto newCollection = args.NewValue().try_as<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>();

		if (oldCollection == newCollection)
		{
			return;
		}

		if (oldCollection && oldCollection.AssociatedObject())
		{
			oldCollection.Detach();
		}

		// The handlers are registered for every collection (not only the ones created by GetBehaviors) and before attaching
		// the behaviors, so that the handlers of the behaviors always run after the ones here when the element is loaded.
		// They are only added or removed when the element gets or loses its first collection: removing the last handler
		// and adding it back would unregister and register the event again, which queues a new Loaded event.
		if (const auto frameworkElement = sender.try_as<winrt::FrameworkElement>())
		{
			const auto tracker = GetBehaviorTracker(frameworkElement);
			if (oldCollection == nullptr)
			{
				tracker->loadedToken = frameworkElement.Loaded(&Interaction::FrameworkElement_Loaded);
				tracker->unloadedToken = frameworkElement.Unloaded(&Interaction::FrameworkElement_Unloaded);
			}
			else if (newCollection == nullptr)
			{
				frameworkElement.Loaded(tracker->loadedToken);
				frameworkElement.Unloaded(tracker->unloadedToken);
			}
		}

		if (newCollection)
		{
			newCollection.Attach(sender);
		}
	}

	void Interaction::FrameworkElement_Loaded(
		winrt::IInspectable const& sender,
		[[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		if (const auto frameworkElement = sender.try_as<winrt::FrameworkElement>())
		{
			if (const auto behaviors = frameworkElement.GetValue(BehaviorsProperty())
										   .try_as<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>())
			{
				if (!behaviors.AssociatedObject())
				{
					behaviors.Attach(frameworkElement);
				}
			}
		}
	}

	void Interaction::FrameworkElement_Unloaded(
		winrt::IInspectable const& sender,
		[[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		if (const auto frameworkElement = sender.try_as<winrt::FrameworkElement>())
		{
			if (const auto behaviors = frameworkElement.GetValue(BehaviorsProperty())
										   .try_as<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>())
			{
				if (!frameworkElement.IsLoaded() && behaviors.AssociatedObject() == frameworkElement)
				{
					behaviors.Detach();
				}
			}
		}
	}
}
