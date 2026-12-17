#include "pch.h"
#include "winrt_module_imports.h"
#include "TokenizingTextBoxStyleSelector.h"
#if __has_include("TokenizingTextBoxStyleSelector.g.cpp")
#include "TokenizingTextBoxStyleSelector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	TokenizingTextBoxStyleSelector::TokenizingTextBoxStyleSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenizingTextBoxStyleSelector::~TokenizingTextBoxStyleSelector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::Style TokenizingTextBoxStyleSelector::SelectStyleCore(winrt::IInspectable const& item, [[maybe_unused]] winrt::DependencyObject const& container)
	{
		if (item.try_as<ITokenStringContainer>())
		{
			return TextStyle;
		}

		return TokenStyle;
	}
}
