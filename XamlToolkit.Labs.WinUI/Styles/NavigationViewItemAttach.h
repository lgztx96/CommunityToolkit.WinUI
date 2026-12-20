#pragma once

#include "NavigationViewItemAttach.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct NavigationViewItemAttach
	{
		static void EnsureProperties();

		static inline GlobalDependencyProperty SelectedIconProperty;

		static inline GlobalDependencyProperty ShowNotificationDotProperty;

		static inline GlobalDependencyProperty UnselectedIconProperty;

		static inline GlobalDependencyProperty StaticIconVisibilityProperty;

		[[nodiscard]] static winrt::IInspectable GetSelectedIcon(winrt::DependencyObject const& obj);
		static void SetSelectedIcon(winrt::DependencyObject const& obj, winrt::IInspectable const& value);

		[[nodiscard]] static bool GetShowNotificationDot(winrt::DependencyObject const& obj);
		static void SetShowNotificationDot(winrt::DependencyObject const& obj, bool value);

		[[nodiscard]] static winrt::IInspectable GetUnselectedIcon(winrt::DependencyObject const& obj);
		static void SetUnselectedIcon(winrt::DependencyObject const& obj, winrt::IInspectable const& value);

		[[nodiscard]] static winrt::Visibility GetStaticIconVisibility(DependencyObject const& obj);
		static void SetStaticIconVisibility(winrt::DependencyObject const& obj, winrt::Visibility const& value);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct NavigationViewItemAttach : NavigationViewItemAttachT<NavigationViewItemAttach, implementation::NavigationViewItemAttach>
	{
		NavigationViewItemAttach()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
