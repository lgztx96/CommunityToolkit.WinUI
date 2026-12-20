#pragma once

#include "AnimationScope.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include "Interfaces/ITimeline.h"
#include "Builders/AnimationBuilder.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media::Animation;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	/// <summary>
	/// A container of ITimeline elements that can be used to conceptually group animations
	/// together and to assign shared properties to be applied to all the contained items automatically.
	/// Implements ITimeline as a C++ interface for AnimationBuilder integration.
	/// </summary>
	struct AnimationScope : ReferenceTracker<AnimationScope, AnimationScopeT, ITimeline>
	{
		AnimationScope();

		~AnimationScope();

		static void EnsureProperties();

		/// <summary>
		/// Gets or sets the optional initial delay for the animation.
		/// </summary>
		winrt::IReference<winrt::TimeSpan> Delay() const
		{
			return GetValue(DelayProperty()).try_as<winrt::IReference<winrt::TimeSpan>>();
		}
		void Delay(winrt::IReference<winrt::TimeSpan> const& value)
		{
			SetValue(DelayProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Gets or sets the animation duration.
		/// </summary>
		winrt::IReference<winrt::TimeSpan> Duration() const
		{
			return GetValue(DurationProperty()).try_as<winrt::IReference<winrt::TimeSpan>>();
		}
		void Duration(winrt::IReference<winrt::TimeSpan> const& value)
		{
			SetValue(DurationProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Gets or sets the optional easing function type for the animation.
		/// </summary>
		winrt::IReference<enum EasingType> EasingType() const
		{
			return GetValue(EasingTypeProperty()).try_as<winrt::IReference<enum EasingType>>();
		}
		void EasingType(winrt::IReference<enum EasingType> const& value)
		{
			SetValue(EasingTypeProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Gets or sets the optional easing function mode for the animation.
		/// </summary>
		winrt::IReference<winrt::EasingMode> EasingMode() const
		{
			return GetValue(EasingModeProperty()).try_as<winrt::IReference<winrt::EasingMode>>();
		}
		void EasingMode(winrt::IReference<winrt::EasingMode> const& value)
		{
			SetValue(EasingModeProperty(), winrt::box_value(value));
		}

		winrt::XamlToolkit::WinUI::Animations::AnimationBuilder& AppendToBuilder(
			winrt::XamlToolkit::WinUI::Animations::AnimationBuilder& builder,
			std::optional<winrt::TimeSpan> delayHint = std::nullopt,
			std::optional<winrt::TimeSpan> durationHint = std::nullopt,
			std::optional<enum EasingType> easingTypeHint = std::nullopt,
			std::optional<winrt::EasingMode> easingModeHint = std::nullopt) override;

		/// <summary>
		/// Dependency property for Delay.
		/// </summary>
		static GlobalDependencyProperty DelayProperty;

		/// <summary>
		/// Dependency property for Duration.
		/// </summary>
		static GlobalDependencyProperty DurationProperty;

		/// <summary>
		/// Dependency property for EasingType.
		/// </summary>
		static GlobalDependencyProperty EasingTypeProperty;

		/// <summary>
		/// Dependency property for EasingMode.
		/// </summary>
		static GlobalDependencyProperty EasingModeProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct AnimationScope : AnimationScopeT<AnimationScope, implementation::AnimationScope>
	{
		AnimationScope()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
