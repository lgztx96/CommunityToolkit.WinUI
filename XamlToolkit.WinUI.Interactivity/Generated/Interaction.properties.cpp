#include "pch.h"
#include "winrt_module_imports.h"
#include "../Interaction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void Interaction::EnsureProperties()
	{
		if (!BehaviorsProperty)
		{
			BehaviorsProperty = winrt::DependencyProperty::RegisterAttached(
				L"Behaviors",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::BehaviorCollection>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::Interaction>(),
				winrt::PropertyMetadata(nullptr, &Interaction::OnBehaviorsChanged));
		}
		if (!BehaviorTrackerProperty)
		{
			BehaviorTrackerProperty = winrt::DependencyProperty::RegisterAttached(
				L"BehaviorTracker",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::Interaction>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
