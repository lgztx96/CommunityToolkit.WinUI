#pragma once

#include "TokenItem.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct TokenItem : ReferenceTracker<TokenItem, TokenItemT>
	{
		static constexpr std::wstring_view IconLeftState = L"IconLeft";
		static constexpr std::wstring_view IconOnlyState = L"IconOnly";
		static constexpr std::wstring_view ContentOnlyState = L"ContentOnly";
		static constexpr std::wstring_view RemoveButtonVisibleState = L"RemoveButtonVisible";
		static constexpr std::wstring_view RemoveButtonNotVisibleState = L"RemoveButtonNotVisible";
		static constexpr std::wstring_view TokenItemRemoveButtonName = L"PART_RemoveButton";

		TokenItem();

		~TokenItem();

		void OnApplyTemplate();

		static void EnsureProperties();

		void OnContentChanged(winrt::IInspectable const& oldContent, winrt::IInspectable const& newContent);

		virtual void OnIconPropertyChanged(winrt::IconElement const& oldValue, winrt::IconElement const& newValue);

		virtual void OnIsRemoveablePropertyChanged(bool oldValue, bool newValue);

		xtk::untyped_event<winrt::XamlToolkit::Labs::WinUI::TokenItemRemovingEventArgs> Removing{ this };

		static GlobalDependencyProperty IsRemoveableProperty;

		static GlobalDependencyProperty IconProperty;

		bool IsRemoveable() const
		{
			return winrt::unbox_value<bool>(GetValue(IsRemoveableProperty()));
		}

		void IsRemoveable(bool value)
		{
			SetValue(IsRemoveableProperty(), winrt::box_value(value));
		}

		winrt::IconElement Icon() const
		{
			return GetValue(IconProperty()).try_as<winrt::IconElement>();
		}

		void Icon(winrt::IconElement const& value)
		{
			SetValue(IconProperty(), value);
		}

		winrt::event_token _removingToken;

		bool _isRemoveableSetByView{ false };

	private:
		void TokenItemRemoveButton_Click(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void ContentChanged();

		void IconChanged();

		void IsRemoveableChanged();

		tracker_ref<winrt::ButtonBase> _tokenItemRemoveButton{ this };
		winrt::event_token _removeButtonClickToken;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct TokenItem : TokenItemT<TokenItem, implementation::TokenItem>
	{
		TokenItem()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
