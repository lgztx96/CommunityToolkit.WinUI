#include "pch.h"
#include "winrt_module_imports.h"
#include "TextIconExtension.h"
#if __has_include("TextIconExtension.g.cpp")
#include "TextIconExtension.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	TextIconExtension::TextIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TextIconExtension::~TextIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	// Out-of-line definition: an inline thread_local member would emit a TLS
	// init function in every TU and MinGW's ld rejects the duplicates.
	thread_local winrt::FontFamily TextIconExtension::symbolThemeFontFamily{ nullptr };

	winrt::FontFamily TextIconExtension::SymbolThemeFontFamily()
	{
		if (!symbolThemeFontFamily)
		{
			symbolThemeFontFamily = winrt::FontFamily(L"Segoe Fluent Icons,Segoe MDL2 Assets");
		}

		return symbolThemeFontFamily;
	}

	winrt::IInspectable TextIconExtension::ProvideValue() const
	{
		return nullptr;
	}

	winrt::IInspectable TextIconExtension::ProvideValue([[maybe_unused]] winrt::IXamlServiceProvider const& provider) const
	{
		return ProvideValue();
	}
}
