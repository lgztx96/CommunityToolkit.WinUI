#pragma once

#include "SymbolIconSourceExtension.g.h"
#include "TextIconExtension.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct SymbolIconSourceExtension : SymbolIconSourceExtensionT<SymbolIconSourceExtension, implementation::TextIconExtension>
	{
		SymbolIconSourceExtension();

		~SymbolIconSourceExtension();

		wil::single_threaded_rw_property<winrt::Symbol> Symbol;

		winrt::IInspectable ProvideValue() const override;

		winrt::IInspectable ProvideValue(winrt::IXamlServiceProvider const& provider) const override;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct SymbolIconSourceExtension : SymbolIconSourceExtensionT<SymbolIconSourceExtension, implementation::SymbolIconSourceExtension>
	{
	};
}
