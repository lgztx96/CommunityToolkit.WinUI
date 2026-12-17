#include "pch.h"
#include "winrt_module_imports.h"
#include "ClipAnimation.h"
#if __has_include("ClipAnimation.g.cpp")
#include "ClipAnimation.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	ClipAnimation::ClipAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ClipAnimation::~ClipAnimation()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	Animations::AnimationBuilder& ClipAnimation::AppendToBuilder(
		Animations::AnimationBuilder& builder,
		std::optional<winrt::TimeSpan> delayHint,
		std::optional<winrt::TimeSpan> durationHint,
		std::optional<enum EasingType> easingTypeHint,
		std::optional<winrt::EasingMode> easingModeHint)
	{
		auto to = To();

		if (!to)
		{
			throw winrt::hresult_invalid_argument(L"ClipAnimation.To must be set.");
		}

		std::optional<Thickness> from = From();

		const auto delay = Delay();
		const auto duration = Duration();
		const auto easingType = EasingType();
		const auto easingMode = EasingMode();

		return builder.Clip(
			to.Value(),
			from,
			delay ? delay.Value() : delayHint,
			duration ? duration.Value() : durationHint,
			Repeat(),
			easingType ? easingType.Value() : easingTypeHint.value_or(Animations::AnimationExtensions::DefaultEasingType()),
			easingMode ? easingMode.Value() : easingModeHint.value_or(Animations::AnimationExtensions::DefaultEasingMode()));
	}
}
