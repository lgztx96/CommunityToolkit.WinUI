#include "pch.h"
#include "winrt_module_imports.h"
#include "Activity.h"
#if __has_include("Activity.g.cpp")
#include "Activity.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	Activity::Activity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	Activity::~Activity()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	const wil::single_threaded_property<winrt::DependencyProperty> Activity::DelayProperty =
		winrt::DependencyProperty::Register(
			L"Delay",
			winrt::xaml_typename<winrt::IReference<winrt::TimeSpan>>(),
			winrt::xaml_typename<class_type>(),
			winrt::PropertyMetadata{ nullptr });

	winrt::IReference<winrt::TimeSpan> Activity::Delay() const
	{
		return GetValue(DelayProperty()).try_as<winrt::IReference<winrt::TimeSpan>>();
	}

	void Activity::Delay(winrt::IReference<winrt::TimeSpan> const& value)
	{
		SetValue(DelayProperty(), value);
	}

	winrt::IAsyncAction Activity::InvokeAsync([[maybe_unused]] winrt::UIElement element)
	{
		if (auto delay = Delay())
		{
			co_await delay.Value();
		}
	}
}
