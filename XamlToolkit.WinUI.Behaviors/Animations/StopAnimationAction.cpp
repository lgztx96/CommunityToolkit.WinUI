#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "StopAnimationAction.h"
#if __has_include("StopAnimationAction.g.cpp")
#include "StopAnimationAction.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	StopAnimationAction::StopAnimationAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StopAnimationAction::~StopAnimationAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty StopAnimationAction::AnimationProperty{ nullptr };

	GlobalDependencyProperty StopAnimationAction::TargetObjectProperty{ nullptr };

	winrt::IInspectable StopAnimationAction::Execute(winrt::IInspectable const& sender, [[maybe_unused]] winrt::IInspectable const& parameter) const
	{
		auto animation = Animation();
		if (!animation)
		{
			throw winrt::hresult_invalid_argument(L"Animation");
		}

		if (auto target = TargetObject())
		{
			animation.Stop(target);
		}
		else if (auto animationSetOwner = animation.try_as<winrt::XamlToolkit::WinUI::Animations::IAnimationSetOwner>()) //// TODO: Tidy... apply same pattern to Activities?
		{
			if (auto parent = animationSetOwner.ParentReference())
			{
				animation.Stop(parent);
			}
		}
		else
		{
			animation.Stop(sender.try_as<winrt::UIElement>());
		}

		return nullptr;
	}
}
