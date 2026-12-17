#include "pch.h"
#include "winrt_module_imports.h"
#include "MetadataItem.h"
#if __has_include("MetadataItem.g.cpp")
#include "MetadataItem.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	MetadataItem::MetadataItem()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	MetadataItem::~MetadataItem()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
