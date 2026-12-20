#include "pch.h"
#include "winrt_module_imports.h"
#include "AccentColorPaletteSelector.h"
#if __has_include("AccentColorPaletteSelector.g.cpp")
#include "AccentColorPaletteSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	AccentColorPaletteSelector::AccentColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	AccentColorPaletteSelector::~AccentColorPaletteSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
