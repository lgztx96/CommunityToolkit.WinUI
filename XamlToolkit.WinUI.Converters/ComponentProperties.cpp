#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "BoolToObjectConverter.h"
#include "DoubleToObjectConverter.h"
#include "EmptyObjectToObjectConverter.h"
#include "TypeToObjectConverter.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Converters::implementation::BoolToObjectConverter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Converters::implementation::DoubleToObjectConverter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Converters::implementation::EmptyObjectToObjectConverter::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Converters::implementation::TypeToObjectConverter::EnsureProperties();
		});
	}
}
