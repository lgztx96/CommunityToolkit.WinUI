#include "pch.h"
#include "winrt_module_imports.h"
#include "ImageFailedTriggerBehavior.h"
#if __has_include("ImageFailedTriggerBehavior.g.cpp")
#include "ImageFailedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ImageFailedTriggerBehavior::ImageFailedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ImageFailedTriggerBehavior::~ImageFailedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void ImageFailedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source)
	{
		_eventToken = source.ImageFailed({ this, &ImageFailedTriggerBehavior::OnEvent });
	}

	void ImageFailedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::Image const& source)
	{
		source.ImageFailed(_eventToken);
		_eventToken = {};
	}
}
