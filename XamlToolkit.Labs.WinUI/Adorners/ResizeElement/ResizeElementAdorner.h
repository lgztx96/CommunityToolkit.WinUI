#pragma once
#include <xtk/ComponentProperties.h>
#include "ResizeElementAdorner.g.h"
#include "../Adorner.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <array>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct ResizeElementAdorner : ResizeElementAdornerT<ResizeElementAdorner, implementation::Adorner>
	{
		static constexpr std::wstring_view TopThumbPartName = L"TopThumbPart";
		static constexpr std::wstring_view BottomThumbPartName = L"BottomThumbPart";
		static constexpr std::wstring_view LeftThumbPartName = L"LeftThumbPart";
		static constexpr std::wstring_view RightThumbPartName = L"RightThumbPart";
		static constexpr std::wstring_view TopLeftThumbPartName = L"TopLeftThumbPart";
		static constexpr std::wstring_view TopRightThumbPartName = L"TopRightThumbPart";
		static constexpr std::wstring_view BottomLeftThumbPartName = L"BottomLeftThumbPart";
		static constexpr std::wstring_view BottomRightThumbPartName = L"BottomRightThumbPart";

		ResizeElementAdorner();

		~ResizeElementAdorner();

		winrt::FrameworkElement AdornedElement() const noexcept
		{
			return base_type::AdornedElement().try_as<winrt::FrameworkElement>();
		}

		void OnApplyTemplate() override;

		void OnAttached() override;

		void OnDetaching() override;

	private:
		void OnTargetManipulated(winrt::IInspectable const& sender, winrt::ManipulationDeltaRoutedEventArgs const& e);

		void OnTargetControlResized(winrt::XamlToolkit::Labs::WinUI::ResizeThumb const& sender, ITargetControlResizedEventArgs const& args);

		winrt::XamlToolkit::Labs::WinUI::ResizeThumb TopThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb BottomThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb LeftThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb RightThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb TopLeftThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb TopRightThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb BottomLeftThumbPart{ nullptr };
		winrt::XamlToolkit::Labs::WinUI::ResizeThumb BottomRightThumbPart{ nullptr };

		winrt::UIElement::ManipulationDelta_revoker _manipulationDeltaRevoker;
		std::array<winrt::event_token, 8> _thumbTokens{};
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct ResizeElementAdorner : ResizeElementAdornerT<ResizeElementAdorner, implementation::ResizeElementAdorner>
	{
		ResizeElementAdorner()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
