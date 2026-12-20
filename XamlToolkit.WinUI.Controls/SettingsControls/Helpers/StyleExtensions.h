#pragma once

#include "StyleExtensions.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "ResourceDictionaryExtensions.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <rpcndr.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	MIDL_INTERFACE("BE6759D0-57BA-4F6E-A853-7833006BC60D")
	IStyleExtensionResourceDictionary : ::IUnknown{};

	struct StyleExtensionResourceDictionary : winrt::ResourceDictionaryT<StyleExtensionResourceDictionary, IStyleExtensionResourceDictionary>
	{
	};

	struct StyleExtensions
	{
		static void EnsureProperties();

		static winrt::ResourceDictionary GetResources(winrt::Style const& obj);

		static void SetResources(winrt::Style const& obj, winrt::ResourceDictionary const& value);

		static void ResourcesChanged(winrt::DependencyObject const& sender, winrt::DependencyPropertyChangedEventArgs const& e);

		static void ForceControlToReloadThemeResources(winrt::FrameworkElement const& frameworkElement);

		static GlobalDependencyProperty ResourcesProperty;
	};
}

#if defined(__MINGW32__)
__CRT_UUID_DECL(winrt::XamlToolkit::WinUI::Controls::implementation::IStyleExtensionResourceDictionary,
	0xBE6759D0, 0x57BA, 0x4F6E, 0xA8, 0x53, 0x78, 0x33, 0x00, 0x6B, 0xC6, 0x0D)
#endif

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct StyleExtensions : StyleExtensionsT<StyleExtensions, implementation::StyleExtensions>
	{
		StyleExtensions()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
