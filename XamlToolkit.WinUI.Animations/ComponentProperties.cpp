#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "ConnectedAnimations/Connected.h"
#include "Explicit.h"
#include "Implicit.h"
#include "ItemsReorderAnimation.h"
#include "Xaml/Abstract/Animation.h"
#include "Xaml/Abstract/KeyFrame.h"
#include "Xaml/Activities/Activity.h"
#include "Xaml/Activities/StartAnimationActivity.h"
#include "Xaml/Activities/StopAnimationActivity.h"
#include "Xaml/AnimationScope.h"
#include "Xaml/KeyFrames/ColorKeyFrame.h"
#include "Xaml/KeyFrames/QuaternionKeyFrame.h"
#include "Xaml/KeyFrames/ScalarKeyFrame.h"
#include "Xaml/KeyFrames/ThicknessKeyFrame.h"
#include "Xaml/KeyFrames/Vector2KeyFrame.h"
#include "Xaml/KeyFrames/Vector3KeyFrame.h"
#include "Xaml/KeyFrames/Vector4KeyFrame.h"
#include "Xaml/Default/AnchorPointAnimation.h"
#include "Xaml/Default/CenterPointAnimation.h"
#include "Xaml/Default/ClipAnimation.h"
#include "Xaml/Default/OffsetAnimation.h"
#include "Xaml/Default/OpacityAnimation.h"
#include "Xaml/Default/OrientationAnimation.h"
#include "Xaml/Default/RotationAnimation.h"
#include "Xaml/Default/RotationAxisAnimation.h"
#include "Xaml/Default/RotationInDegreesAnimation.h"
#include "Xaml/Default/ScaleAnimation.h"
#include "Xaml/Default/SizeAnimation.h"
#include "Xaml/Default/TranslationAnimation.h"
#include "Xaml/Custom/ColorAnimation.h"
#include "Xaml/Custom/QuaternionAnimation.h"
#include "Xaml/Custom/ScalarAnimation.h"
#include "Xaml/Custom/Vector2Animation.h"
#include "Xaml/Custom/Vector3Animation.h"
#include "Xaml/Custom/Vector4Animation.h"
#include "Xaml/Shadows/BlurRadiusDropShadowAnimation.h"
#include "Xaml/Shadows/ColorDropShadowAnimation.h"
#include "Xaml/Shadows/OffsetDropShadowAnimation.h"
#include "Xaml/Shadows/OpacityDropShadowAnimation.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::Connected::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Explicit::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Implicit::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ItemsReorderAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Animation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::KeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Activity::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::StartAnimationActivity::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::StopAnimationActivity::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::AnimationScope::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ColorKeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::QuaternionKeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ScalarKeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ThicknessKeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector2KeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector3KeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector4KeyFrame::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::AnchorPointAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::CenterPointAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ClipAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::OffsetAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::OpacityAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::OrientationAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::RotationAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::RotationAxisAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::RotationInDegreesAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ScaleAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::SizeAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::TranslationAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ColorAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::QuaternionAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ScalarAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector2Animation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector3Animation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::Vector4Animation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::BlurRadiusDropShadowAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::ColorDropShadowAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::OffsetDropShadowAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Animations::implementation::OpacityDropShadowAnimation::EnsureProperties();
		});
	}
}
