#pragma once

#include "StartAnimationActivity.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "Activity.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	struct StartAnimationActivity : StartAnimationActivityT<StartAnimationActivity, Activity>
	{
	public:
		StartAnimationActivity();

		~StartAnimationActivity();

		static void EnsureProperties();

		winrt::XamlToolkit::WinUI::Animations::AnimationSet Animation() const
		{
			return GetValue(AnimationProperty()).try_as<winrt::XamlToolkit::WinUI::Animations::AnimationSet>();
		}
		void Animation(winrt::XamlToolkit::WinUI::Animations::AnimationSet const& value)
		{
			SetValue(AnimationProperty(), winrt::box_value(value));
		}

		winrt::UIElement TargetObject() const
		{
			return GetValue(TargetObjectProperty()).try_as<winrt::UIElement>();
		}

		void TargetObject(winrt::UIElement const& value)
		{
			SetValue(TargetObjectProperty(), winrt::box_value(value));
		}

		winrt::IAsyncAction InvokeAsync(winrt::UIElement element) override;

		static GlobalDependencyProperty AnimationProperty;
		static GlobalDependencyProperty TargetObjectProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct StartAnimationActivity : StartAnimationActivityT<StartAnimationActivity, implementation::StartAnimationActivity>
	{
		StartAnimationActivity()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
