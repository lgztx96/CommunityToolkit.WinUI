#pragma once
#include <xtk/ComponentProperties.h>

#include "UIElementExtensions.g.h"
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Composition.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Input;
	using namespace ::winrt::Microsoft::UI::Composition;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct UIElementExtensions
	{
		static void EnsureProperties();

		static bool GetClipToBounds(winrt::UIElement const& element);

		static void SetClipToBounds(winrt::UIElement const& element, bool value);

		static void OnClipToBoundsPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static GlobalDependencyProperty ClipToBoundsProperty;

		static winrt::Point CoordinatesFrom(winrt::UIElement const& target, winrt::UIElement const& parent);

		static winrt::Point CoordinatesTo(winrt::UIElement const& parent, winrt::UIElement const& target);

#pragma region Mouse
		static winrt::InputSystemCursorShape GetCursor(winrt::FrameworkElement const& obj);

		static void SetCursor(winrt::FrameworkElement const& obj, winrt::InputSystemCursorShape const& value);

		static void CursorChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static GlobalDependencyProperty CursorProperty;
#pragma endregion
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct UIElementExtensions : UIElementExtensionsT<UIElementExtensions, implementation::UIElementExtensions>
	{
		UIElementExtensions()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
