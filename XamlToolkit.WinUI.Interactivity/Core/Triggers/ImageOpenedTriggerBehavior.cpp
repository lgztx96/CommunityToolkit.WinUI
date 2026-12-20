#include "pch.h"
#include "winrt_module_imports.h"
#include "ImageOpenedTriggerBehavior.h"
#if __has_include("ImageOpenedTriggerBehavior.g.cpp")
#include "ImageOpenedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ImageOpenedTriggerBehavior::ImageOpenedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ImageOpenedTriggerBehavior::~ImageOpenedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void ImageOpenedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source)
	{
		_eventToken = source.ImageOpened({ this, &ImageOpenedTriggerBehavior::OnEvent });
	}

	void ImageOpenedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source)
	{
		source.ImageOpened(_eventToken);
		_eventToken = {};
	}
}
