// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#pragma once

#include "UIElementExtensions.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	struct UIElementExtensions
	{
		static void EnsureProperties();

		static winrt::fire_and_forget OnVisualFactoryPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static AttachedVisualFactoryBase GetVisualFactory(winrt::UIElement const& element);

		static void SetVisualFactory(winrt::UIElement const& element, AttachedVisualFactoryBase const& value);

		static GlobalDependencyProperty VisualFactoryProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::Media::factory_implementation
{
	struct UIElementExtensions : UIElementExtensionsT<UIElementExtensions, implementation::UIElementExtensions>
	{
		UIElementExtensions()
		{
			::winrt::XamlToolkit::WinUI::Media::implementation::EnsureProperties();
		}
	};
}
