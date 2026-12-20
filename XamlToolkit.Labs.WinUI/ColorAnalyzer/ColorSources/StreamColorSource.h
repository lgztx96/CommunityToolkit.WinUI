#pragma once
#include "StreamColorSource.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "ColorSource.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Graphics::Imaging;
	using namespace ::winrt::Windows::Storage::Streams;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct StreamColorSource : StreamColorSourceT<StreamColorSource, implementation::ColorSource>
	{
		StreamColorSource();

		~StreamColorSource();

		static void EnsureProperties();

		static GlobalDependencyProperty SourceProperty;

		winrt::IRandomAccessStream Source() const;
		void Source(winrt::IRandomAccessStream const& value);

		winrt::IAsyncOperation<winrt::IRandomAccessStream> GetPixelDataAsync(int requestedSamples) override;

	private:
		static void OnSourceChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct StreamColorSource : StreamColorSourceT<StreamColorSource, implementation::StreamColorSource>
	{
		StreamColorSource()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
