#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "StartAnimationAction.h"
#if __has_include("StartAnimationAction.g.cpp")
#include "StartAnimationAction.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	StartAnimationAction::StartAnimationAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StartAnimationAction::~StartAnimationAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty StartAnimationAction::AnimationProperty{ nullptr };

	GlobalDependencyProperty StartAnimationAction::TargetObjectProperty{ nullptr };

	winrt::IInspectable StartAnimationAction::Execute(
		winrt::IInspectable const& sender,
		[[maybe_unused]] winrt::IInspectable const& parameter) const
	{
		auto animation = Animation();
		if (!animation)
		{
			throw winrt::hresult_invalid_argument(L"Animation");
		}

		if (auto target = TargetObject())
		{
			animation.Start(target);
		}
		else if (auto animationSetOwner = animation.try_as<winrt::XamlToolkit::WinUI::Animations::IAnimationSetOwner>()) //// TODO: Tidy... apply same pattern to Activities?
		{
			if (auto parent = animationSetOwner.ParentReference())
			{
				animation.Start(parent);
			}
		}
		else
		{
			animation.Start(sender.try_as<winrt::UIElement>());
		}

		return nullptr;
	}
}
