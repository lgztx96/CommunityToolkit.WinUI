#pragma once

#include "UrlColorSource.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "ColorSource.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Storage;
	using namespace ::winrt::Windows::Storage::Streams;
	using namespace ::winrt::Windows::Graphics::Imaging;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media::Imaging;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct UrlColorSource : UrlColorSourceT<UrlColorSource, implementation::ColorSource>
	{
		UrlColorSource();

		~UrlColorSource();

		static void EnsureProperties();

		static GlobalDependencyProperty SourceProperty;

		winrt::hstring Source() const;
		void Source(winrt::hstring const& value);

		winrt::IAsyncOperation<winrt::IRandomAccessStream> GetPixelDataAsync(int requestedSamples) override;

	private:
		static void OnSourceChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct UrlColorSource : UrlColorSourceT<UrlColorSource, implementation::UrlColorSource>
	{
		UrlColorSource()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
