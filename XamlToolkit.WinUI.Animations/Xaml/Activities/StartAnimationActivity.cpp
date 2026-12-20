#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "StartAnimationActivity.h"
#if __has_include("StartAnimationActivity.g.cpp")
#include "StartAnimationActivity.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "../AnimationSet.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	StartAnimationActivity::StartAnimationActivity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StartAnimationActivity::~StartAnimationActivity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty StartAnimationActivity::AnimationProperty{ nullptr };

	GlobalDependencyProperty StartAnimationActivity::TargetObjectProperty{ nullptr };

	winrt::IAsyncAction StartAnimationActivity::InvokeAsync(winrt::UIElement element)
	{
		auto strongThis = get_strong();

		auto animation = Animation();

		if (!animation)
		{
			throw winrt::hresult_invalid_argument(L"Animation");
		}

		co_await base_type::InvokeAsync(element);

		auto animationImpl = winrt::get_self<AnimationSet>(animation);

		// If we've specified an explicit target for the animation, we can use that. Otherwise, we can
		// check whether the target animation has an implicit parent. If that's the case, we will use
		// that to start the animation, or just use the input (usually the parent) as fallback.
		if (auto target = TargetObject())
		{
			co_await animation.StartAsync(target);
		}
		else if (!animationImpl->ParentReference())
		{
			co_await animation.StartAsync(element);
		}
		else
		{
			co_await animation.StartAsync();
		}
	}
}
