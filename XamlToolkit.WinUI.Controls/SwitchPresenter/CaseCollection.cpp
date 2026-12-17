#include "pch.h"
#include "winrt_module_imports.h"
#include "CaseCollection.h"
#if __has_include("CaseCollection.g.cpp")
#include "CaseCollection.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	CaseCollection::CaseCollection()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	CaseCollection::~CaseCollection()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
