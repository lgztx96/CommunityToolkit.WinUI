#pragma once
#include <xtk/ComponentProperties.h>

#include "TextIconExtension.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Text.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Text.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI::Text;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Text;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct TextIconExtension : TextIconExtensionT<TextIconExtension>
	{
	private:
		static thread_local winrt::FontFamily symbolThemeFontFamily;

	public:
		TextIconExtension();

		~TextIconExtension();

		wil::single_threaded_rw_property<double> FontSize;

		static winrt::FontFamily SymbolThemeFontFamily();

		wil::single_threaded_rw_property<winrt::FontWeight> FontWeight = Microsoft::UI::Text::FontWeights::Normal();

		wil::single_threaded_rw_property<winrt::FontStyle> FontStyle = Windows::UI::Text::FontStyle::Normal;

		wil::single_threaded_rw_property<winrt::Brush> Foreground{ nullptr };

		wil::single_threaded_rw_property<bool> IsTextScaleFactorEnabled;

		wil::single_threaded_rw_property<bool> MirroredWhenRightToLeft;

		virtual winrt::IInspectable ProvideValue() const;

		virtual winrt::IInspectable ProvideValue(winrt::IXamlServiceProvider const& provider) const;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct TextIconExtension : TextIconExtensionT<TextIconExtension, implementation::TextIconExtension>
	{
	};
}
