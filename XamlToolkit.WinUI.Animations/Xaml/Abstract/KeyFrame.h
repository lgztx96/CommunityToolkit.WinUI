#pragma once

#include "KeyFrame.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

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
	/// A base model representing a keyframe that can be used in XAML.
	/// </summary>
	struct KeyFrame : ReferenceTracker<KeyFrame, KeyFrameT>
	{
		KeyFrame();

		~KeyFrame();

		static void EnsureProperties();

		/// <summary>
		/// Gets or sets the key time for the current keyframe. This is a normalized
		/// value in the [0, 1] range, relative to the total animation duration.
		/// </summary>
		double Key() const
		{
			return winrt::unbox_value<double>(GetValue(KeyProperty()));
		}
		void Key(double value)
		{
			SetValue(KeyProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Gets or sets the optional expression for the keyframe.
		/// </summary>
		winrt::hstring Expression() const
		{
			return winrt::unbox_value_or<winrt::hstring>(GetValue(ExpressionProperty()), L"");
		}
		void Expression(winrt::hstring const& value)
		{
			SetValue(ExpressionProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Gets or sets the optional easing function type for the keyframe.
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
		/// Gets or sets the optional easing function mode for the keyframe.
		/// </summary>
		winrt::IReference<winrt::EasingMode> EasingMode() const
		{
			return GetValue(EasingModeProperty()).try_as<winrt::IReference<winrt::EasingMode>>();
		}
		void EasingMode(winrt::IReference<winrt::EasingMode> const& value)
		{
			SetValue(EasingModeProperty(), winrt::box_value(value));
		}

		/// <summary>
		/// Dependency property for Key.
		/// </summary>
		static GlobalDependencyProperty KeyProperty;

		/// <summary>
		/// Dependency property for Expression.
		/// </summary>
		static GlobalDependencyProperty ExpressionProperty;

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
	struct KeyFrame : KeyFrameT<KeyFrame, implementation::KeyFrame>
	{
		KeyFrame()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
