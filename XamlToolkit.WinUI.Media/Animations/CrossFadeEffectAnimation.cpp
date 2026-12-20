// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include "winrt_module_imports.h"
#include "CrossFadeEffectAnimation.h"
#if __has_include("Animations.CrossFadeEffectAnimation.g.cpp")
#include "Animations.CrossFadeEffectAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Media::Animations::implementation
{
	CrossFadeEffectAnimation::CrossFadeEffectAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	CrossFadeEffectAnimation::~CrossFadeEffectAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}
}