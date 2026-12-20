#pragma once

#include "SurfaceDialOptions.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Input.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::UI::Input;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct SurfaceDialOptions : ReferenceTracker<SurfaceDialOptions, SurfaceDialOptionsT>
	{
		SurfaceDialOptions();

		~SurfaceDialOptions();

		static winrt::XamlToolkit::WinUI::SurfaceDialOptions Default();

		wil::single_threaded_rw_property<RadialControllerMenuKnownIcon> Icon = RadialControllerMenuKnownIcon::Ruler;
		wil::single_threaded_rw_property<double> StepValue{ 0.0 };
		wil::single_threaded_rw_property<bool> EnableHapticFeedback{ true };
		wil::single_threaded_rw_property<double> RotationResolutionInDegrees{ 10.0 };
		wil::single_threaded_rw_property<double> MinValue{ -100.0 };
		wil::single_threaded_rw_property<double> MaxValue{ 100.0 };
		wil::single_threaded_rw_property<bool> EnableTapToNextControl{ true };
		wil::single_threaded_rw_property<bool> EnableMinMaxValue{ false };
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct SurfaceDialOptions : SurfaceDialOptionsT<SurfaceDialOptions, implementation::SurfaceDialOptions>
	{
	};
}
