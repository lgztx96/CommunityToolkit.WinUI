#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "StopAnimationActivity.h"
#if __has_include("StopAnimationActivity.g.cpp")
#include "StopAnimationActivity.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "../AnimationSet.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	StopAnimationActivity::StopAnimationActivity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StopAnimationActivity::~StopAnimationActivity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty StopAnimationActivity::AnimationProperty{ nullptr };

	GlobalDependencyProperty StopAnimationActivity::TargetObjectProperty{ nullptr };

	winrt::IAsyncAction StopAnimationActivity::InvokeAsync(winrt::UIElement element)
	{
		auto strongThis = get_strong();

		auto animation = Animation();

		if (!animation)
		{
			throw winrt::hresult_invalid_argument(L"Animation");
		}

		co_await base_type::InvokeAsync(element);

		auto animationImpl = winrt::get_self<AnimationSet>(animation);

		if (auto target = TargetObject())
		{
			animation.Stop(target);
		}
		else if (!animationImpl->ParentReference())
		{
			animation.Stop(element);
		}
		else
		{
			animation.Stop();
		}
	}
}
