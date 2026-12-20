#include "pch.h"
#include "winrt_module_imports.h"
#include "BaseColorPaletteSelector.h"
#if __has_include("BaseColorPaletteSelector.g.cpp")
#include "BaseColorPaletteSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	BaseColorPaletteSelector::BaseColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BaseColorPaletteSelector::~BaseColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
