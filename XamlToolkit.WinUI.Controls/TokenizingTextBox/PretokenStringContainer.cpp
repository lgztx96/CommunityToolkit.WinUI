#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "PretokenStringContainer.h"
#if __has_include("PretokenStringContainer.g.cpp")
#include "PretokenStringContainer.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	PretokenStringContainer::PretokenStringContainer(bool isLast) : IsLast(isLast)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	PretokenStringContainer::~PretokenStringContainer()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty PretokenStringContainer::TextProperty{ nullptr };

	winrt::hstring PretokenStringContainer::ToString() const
	{
		return Text();
	}
}
