#pragma once

#include "FontIconSourceExtension.g.h"
#include "TextIconExtension.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Text.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Text;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct FontIconSourceExtension : FontIconSourceExtensionT<FontIconSourceExtension, implementation::TextIconExtension>
	{
		FontIconSourceExtension();

		~FontIconSourceExtension();

		wil::single_threaded_rw_property<winrt::hstring> Glyph;

		wil::single_threaded_rw_property<winrt::FontFamily> FontFamily{ nullptr };

		winrt::IInspectable ProvideValue() const override;

		winrt::IInspectable ProvideValue(winrt::IXamlServiceProvider const& provider) const override;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct FontIconSourceExtension : FontIconSourceExtensionT<FontIconSourceExtension, implementation::FontIconSourceExtension>
	{
	};
}
