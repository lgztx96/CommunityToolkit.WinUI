#include "pch.h"
#include "winrt_module_imports.h"
#include "ColorWeightPaletteSelector.h"
#if __has_include("ColorWeightPaletteSelector.g.cpp")
#include "ColorWeightPaletteSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	ColorWeightPaletteSelector::ColorWeightPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorWeightPaletteSelector::~ColorWeightPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
