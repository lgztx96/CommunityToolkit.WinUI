#pragma once

#include "MetadataItem.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct MetadataItem : MetadataItemT<MetadataItem>
	{
		MetadataItem();

		~MetadataItem();

		wil::single_threaded_rw_property<winrt::hstring> Label;
		wil::single_threaded_rw_property<winrt::hstring> AccessibleLabel;
		wil::single_threaded_rw_property<winrt::ICommand> Command;
		wil::single_threaded_rw_property<winrt::IInspectable> CommandParameter;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct MetadataItem : MetadataItemT<MetadataItem, implementation::MetadataItem>
	{
	};
}
