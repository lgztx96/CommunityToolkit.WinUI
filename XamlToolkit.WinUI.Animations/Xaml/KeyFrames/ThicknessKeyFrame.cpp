#include "pch.h"
#include "winrt_module_imports.h"
#include "ThicknessKeyFrame.h"
#if __has_include("ThicknessKeyFrame.g.cpp")
#include "ThicknessKeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ThicknessKeyFrame::ThicknessKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ThicknessKeyFrame::~ThicknessKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> ThicknessKeyFrame::ValueProperty =
		winrt::DependencyProperty::Register(
			L"Value",
			winrt::xaml_typename<winrt::IReference<winrt::Thickness>>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(nullptr));
}
