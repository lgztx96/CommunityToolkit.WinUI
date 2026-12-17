#include "pch.h"
#include "winrt_module_imports.h"
#include "RichSuggestTokenSelectedEventArgs.h"
#if __has_include("RichSuggestTokenSelectedEventArgs.g.cpp")
#include "RichSuggestTokenSelectedEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	RichSuggestTokenSelectedEventArgs::RichSuggestTokenSelectedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RichSuggestTokenSelectedEventArgs::RichSuggestTokenSelectedEventArgs(winrt::XamlToolkit::WinUI::Controls::RichSuggestToken const& token, winrt::Microsoft::UI::Text::ITextRange const& range) : Token(token), Range(range)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RichSuggestTokenSelectedEventArgs::~RichSuggestTokenSelectedEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
