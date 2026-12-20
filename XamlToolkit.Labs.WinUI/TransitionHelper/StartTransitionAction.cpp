#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "StartTransitionAction.h"
#include "TransitionHelper.h"
#if __has_include("StartTransitionAction.g.cpp")
#include "StartTransitionAction.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	StartTransitionAction::StartTransitionAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	StartTransitionAction::~StartTransitionAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty StartTransitionAction::TransitionProperty{ nullptr };

	winrt::IInspectable StartTransitionAction::Execute(
		[[maybe_unused]] winrt::IInspectable const& sender,
		[[maybe_unused]] winrt::IInspectable const& parameter) const
	{
		auto transition = Transition();
		auto source = Source();
		auto target = Target();
		if (!transition || !source || !target)
		{
			throw winrt::hresult_invalid_argument(L"Transition, Source and Target are required.");
		}

		transition.Source(source);
		transition.Target(target);
		transition.StartAsync();

		return nullptr;
	}
}
