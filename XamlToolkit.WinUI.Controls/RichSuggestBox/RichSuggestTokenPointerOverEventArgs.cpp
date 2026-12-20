#include "pch.h"
#include "winrt_module_imports.h"
#include "RichSuggestTokenPointerOverEventArgs.h"
#if __has_include("RichSuggestTokenPointerOverEventArgs.g.cpp")
#include "RichSuggestTokenPointerOverEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	RichSuggestTokenPointerOverEventArgs::RichSuggestTokenPointerOverEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RichSuggestTokenPointerOverEventArgs::RichSuggestTokenPointerOverEventArgs(
		winrt::XamlToolkit::WinUI::Controls::RichSuggestToken const& token,
		winrt::Microsoft::UI::Text::ITextRange const& range,
		winrt::Microsoft::UI::Input::PointerPoint const& point)
		: Token(token), Range(range), CurrentPoint(point)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RichSuggestTokenPointerOverEventArgs::~RichSuggestTokenPointerOverEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
