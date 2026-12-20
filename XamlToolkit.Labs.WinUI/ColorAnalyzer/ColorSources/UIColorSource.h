#pragma once

#include "UIColorSource.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "ColorSource.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::Windows::Storage::Streams;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media::Imaging;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct UIColorSource : UIColorSourceT<UIColorSource, implementation::ColorSource>
	{
		UIColorSource();

		~UIColorSource();

		static void EnsureProperties();

		static GlobalDependencyProperty SourceProperty;

		winrt::UIElement Source() const;
		void Source(winrt::UIElement const& value);

		winrt::IAsyncOperation<winrt::IRandomAccessStream> GetPixelDataAsync(int requestedSamples) override;

	private:
		static void OnSourceChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct UIColorSource : UIColorSourceT<UIColorSource, implementation::UIColorSource>
	{
		UIColorSource()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
