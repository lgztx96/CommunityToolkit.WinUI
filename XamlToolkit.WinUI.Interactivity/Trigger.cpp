#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "Trigger.h"
#include "ActionCollection.h"
#if __has_include("Trigger.g.cpp")
#include "Trigger.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	Trigger::Trigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Trigger::~Trigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty Trigger::ActionsProperty{ nullptr };

	winrt::XamlToolkit::WinUI::Interactivity::ActionCollection Trigger::Actions()
	{
		auto actionCollection = GetValue(ActionsProperty()).try_as<winrt::XamlToolkit::WinUI::Interactivity::ActionCollection>();
		if (actionCollection == nullptr)
		{
			actionCollection = winrt::make<winrt::XamlToolkit::WinUI::Interactivity::implementation::ActionCollection>();
			SetValue(ActionsProperty(), actionCollection);
		}

		return actionCollection;
	}
}
