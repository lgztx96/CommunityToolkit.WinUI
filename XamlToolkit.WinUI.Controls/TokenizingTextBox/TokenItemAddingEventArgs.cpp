#include "pch.h"
#include "winrt_module_imports.h"
#include "TokenItemAddingEventArgs.h"
#if __has_include("TokenItemAddingEventArgs.g.cpp")
#include "TokenItemAddingEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	TokenItemAddingEventArgs::TokenItemAddingEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenItemAddingEventArgs::TokenItemAddingEventArgs(winrt::hstring const& token) : TokenText(token)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenItemAddingEventArgs::~TokenItemAddingEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
