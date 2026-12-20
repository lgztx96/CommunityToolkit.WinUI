#pragma once

#include "NullToTransparentConverter.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct NullToTransparentConverter : NullToTransparentConverterT<NullToTransparentConverter>
	{
		NullToTransparentConverter();

		~NullToTransparentConverter();

		winrt::IInspectable Convert(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language);

		winrt::IInspectable ConvertBack(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language);
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct NullToTransparentConverter : NullToTransparentConverterT<NullToTransparentConverter, implementation::NullToTransparentConverter>
	{
	};
}
