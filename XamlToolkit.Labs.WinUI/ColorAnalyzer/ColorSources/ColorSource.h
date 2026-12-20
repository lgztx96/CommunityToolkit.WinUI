#pragma once

#include "ColorSource.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Storage::Streams;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct ColorSource : ReferenceTracker<ColorSource, ColorSourceT>
	{
		ColorSource();

		~ColorSource();

		xtk::untyped_event<winrt::IInspectable> SourceUpdated{ this };

		virtual winrt::IAsyncOperation<winrt::IRandomAccessStream> GetPixelDataAsync([[maybe_unused]] int32_t requestedSamples) { return nullptr; };

		void InvokeSourceUpdated() { SourceUpdated.invoke(*this, nullptr); }
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct ColorSource : ColorSourceT<ColorSource, implementation::ColorSource>
	{
		ColorSource()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
