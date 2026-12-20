#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "FocusTarget.h"
#if __has_include("FocusTarget.g.cpp")
#include "FocusTarget.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	FocusTarget::FocusTarget()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	FocusTarget::~FocusTarget()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty FocusTarget::ControlProperty{ nullptr };

	void FocusTarget::OnControlChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& args)
	{
		if (auto target = d.try_as<winrt::XamlToolkit::WinUI::Behaviors::FocusTarget>())
		{
			if (auto impl = winrt::get_self<FocusTarget>(target))
			{
				impl->ControlChanged.invoke(target, nullptr);
			}
		}
	}
}
