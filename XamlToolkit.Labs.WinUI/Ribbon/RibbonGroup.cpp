#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "RibbonGroup.h"
#if __has_include("RibbonGroup.g.cpp")
#include "RibbonGroup.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	GlobalDependencyProperty RibbonGroup::ContentProperty{ nullptr };

	GlobalDependencyProperty RibbonGroup::LabelProperty{ nullptr };

	RibbonGroup::RibbonGroup()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RibbonGroup::~RibbonGroup()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void RibbonGroup::OnApplyTemplate()
	{
		base_type::OnApplyTemplate();
	}
}
