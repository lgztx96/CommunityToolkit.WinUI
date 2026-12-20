#pragma once

#include "BoolToObjectConverter.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	struct BoolToObjectConverter : ReferenceTracker<BoolToObjectConverter, BoolToObjectConverterT>
	{
		BoolToObjectConverter();

		~BoolToObjectConverter();

		static void EnsureProperties();

		winrt::IInspectable TrueValue() const;
		void TrueValue(winrt::IInspectable const& value);

		winrt::IInspectable FalseValue() const;
		void FalseValue(winrt::IInspectable const& value);

		static GlobalDependencyProperty TrueValueProperty;
		static GlobalDependencyProperty FalseValueProperty;

		winrt::IInspectable Convert(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language) const;

		winrt::IInspectable ConvertBack(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, winrt::hstring const& language) const;
	};
}

namespace winrt::XamlToolkit::WinUI::Converters::factory_implementation
{
	struct BoolToObjectConverter : BoolToObjectConverterT<BoolToObjectConverter, implementation::BoolToObjectConverter>
	{
		BoolToObjectConverter()
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::EnsureProperties();
		}
	};
}
