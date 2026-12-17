#include "pch.h"
#include "winrt_module_imports.h"
#include "TranslationAnimation.h"
#if __has_include("TranslationAnimation.g.cpp")
#include "TranslationAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	TranslationAnimation::TranslationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TranslationAnimation::~TranslationAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}
