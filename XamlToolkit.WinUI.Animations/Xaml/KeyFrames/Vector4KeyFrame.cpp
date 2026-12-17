#include "pch.h"
#include "winrt_module_imports.h"
#include "Vector4KeyFrame.h"
#if __has_include("Vector4KeyFrame.g.cpp")
#include "Vector4KeyFrame.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Vector4KeyFrame::Vector4KeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Vector4KeyFrame::~Vector4KeyFrame()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> Vector4KeyFrame::ValueProperty =
		winrt::DependencyProperty::Register(
			L"Value",
			winrt::xaml_typename<winrt::hstring>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata(nullptr));
}
