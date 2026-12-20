#include "pch.h"
#include "winrt_module_imports.h"
#include "RangeChangedEventArgs.h"
#if __has_include("RangeChangedEventArgs.g.cpp")
#include "RangeChangedEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	RangeChangedEventArgs::RangeChangedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RangeChangedEventArgs::RangeChangedEventArgs(double oldValue, double newValue, RangeSelectorProperty changedRangeProperty)
		: OldValue(oldValue), NewValue(newValue), ChangedRangeProperty(changedRangeProperty)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RangeChangedEventArgs::~RangeChangedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
