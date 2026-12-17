#include "pch.h"
#include "winrt_module_imports.h"
#include "ScalarKeyFrame.h"
#if __has_include("ScalarKeyFrame.g.cpp")
#include "ScalarKeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ScalarKeyFrame::ScalarKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ScalarKeyFrame::~ScalarKeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> ScalarKeyFrame::ValueProperty =
		winrt::DependencyProperty::Register(
			L"Value",
			winrt::xaml_typename<winrt::IReference<double>>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(nullptr));
}
