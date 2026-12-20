#pragma once

#include "FrameworkElementExtensions.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::UI::Xaml::Interop;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct AncestorTracker : winrt::implements<AncestorTracker, winrt::IInspectable>
	{
		winrt::event_token loadedToken;
		winrt::event_token unloadedToken;
	};

	struct FrameworkElementExtensions
	{
		static void EnsureProperties();

		static void AncestorType_PropertyChanged(winrt::DependencyObject const& obj, winrt::DependencyPropertyChangedEventArgs const& args);

		static void FrameworkElement_Loaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		static void FrameworkElement_Unloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		static winrt::IInspectable GetAncestor(winrt::DependencyObject const& obj);

		static void SetAncestor(winrt::DependencyObject const& obj, winrt::IInspectable const& value);

		static winrt::TypeName GetAncestorType(winrt::FrameworkElement const& obj);

		static void SetAncestorType(winrt::FrameworkElement const& obj, winrt::TypeName const& value);

		static winrt::com_ptr<AncestorTracker> GetAncestorTracker(winrt::FrameworkElement const& element);

		static inline GlobalDependencyProperty AncestorProperty;

		static inline GlobalDependencyProperty AncestorTypeProperty;

		static inline GlobalDependencyProperty AncestorTrackerProperty;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct FrameworkElementExtensions : FrameworkElementExtensionsT<FrameworkElementExtensions, implementation::FrameworkElementExtensions>
	{
		FrameworkElementExtensions()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}