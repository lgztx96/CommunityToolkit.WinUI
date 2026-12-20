#pragma once

#include "StartAnimationAction.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/XamlToolkit.WinUI.Animations.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	/// <summary>
	/// An IAction implementation that can trigger a target AnimationSet instance.
	/// </summary>
	struct StartAnimationAction : ReferenceTracker<StartAnimationAction, StartAnimationActionT>
	{
		StartAnimationAction();

		~StartAnimationAction();

		static void EnsureProperties();

		/// <summary>
		/// Gets or sets the linked AnimationSet instance to invoke.
		/// </summary>
		winrt::XamlToolkit::WinUI::Animations::AnimationSet Animation() const
		{
			return GetValue(AnimationProperty()).try_as<winrt::XamlToolkit::WinUI::Animations::AnimationSet>();
		}
		void Animation(winrt::XamlToolkit::WinUI::Animations::AnimationSet const& value)
		{
			SetValue(AnimationProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Identifies the Animation dependency property.
		/// </summary>
		static GlobalDependencyProperty AnimationProperty;

		/// <summary>
		/// Gets or sets the object to start the specified animation on. If not specified, will use the current object the parent animation is running on.
		/// </summary>
		winrt::UIElement TargetObject() const
		{
			return GetValue(TargetObjectProperty()).try_as<winrt::UIElement>();
		}
		void TargetObject(winrt::UIElement const& value)
		{
			SetValue(TargetObjectProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Identifies the TargetObject dependency property.
		/// </summary>
		static GlobalDependencyProperty TargetObjectProperty;

		/// <summary>
		/// Executes the action.
		/// </summary>
		winrt::IInspectable Execute(winrt::IInspectable const& sender, winrt::IInspectable const& parameter) const;
	};
}

namespace winrt::XamlToolkit::WinUI::Behaviors::factory_implementation
{
	struct StartAnimationAction : StartAnimationActionT<StartAnimationAction, implementation::StartAnimationAction>
	{
		StartAnimationAction()
		{
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::EnsureProperties();
		}
	};
}
