#include "pch.h"
#include "winrt_module_imports.h"
#include "TokenItemRemovingEventArgs.h"
#if __has_include("TokenItemRemovingEventArgs.g.cpp")
#include "TokenItemRemovingEventArgs.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	TokenItemRemovingEventArgs::TokenItemRemovingEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenItemRemovingEventArgs::TokenItemRemovingEventArgs(winrt::Windows::Foundation::IInspectable const& item, winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& token) : Item(item), Token(token)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenItemRemovingEventArgs::~TokenItemRemovingEventArgs()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
