#pragma once

#include "TokenizingTextBoxItem.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Data;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct TokenizingTextBoxItem : ReferenceTracker<TokenizingTextBoxItem, TokenizingTextBoxItemT>
	{

		tracker_ref<winrt::TextBox> _autoSuggestTextBox{ this };
		winrt::event_token _clearClickedToken;

		winrt::event_token _clearAllActionToken;
		winrt::event_token _gotFocusToken;
		winrt::event_token _lostFocusToken;

		TokenizingTextBoxItem();

		~TokenizingTextBoxItem();

		static void EnsureProperties();

		static winrt::fire_and_forget final_release(std::unique_ptr<TokenizingTextBoxItem> self);

		void OnApplyTemplate();

		xtk::typed_event<winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem, winrt::RoutedEventArgs> AutoSuggestTextBoxLoaded{ this };

		xtk::typed_event<Controls::TokenizingTextBoxItem, RoutedEventArgs> ClearClicked{ this };

		xtk::typed_event<Controls::TokenizingTextBoxItem, RoutedEventArgs> ClearAllAction{ this };

		wil::single_threaded_rw_property<bool> UseCharacterAsUser;

		void UpdateText(winrt::hstring const& text);

		static GlobalDependencyProperty ClearButtonStyleProperty;

		winrt::Style ClearButtonStyle() const
		{
			return GetValue(ClearButtonStyleProperty()).try_as<winrt::Style>();
		}

		void ClearButtonStyle(winrt::Style const& value)
		{
			SetValue(ClearButtonStyleProperty(), value);
		}

		winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox Owner() const
		{
			return _owner.get();
		}

		void Owner(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox const& value)
		{
			_owner = value;
		}

		void UpdateAutoSuggestBoxAppearance(winrt::DependencyProperty const& property);

		void UpdateAutoSuggestBoxAppearance();

	private:
		void ClearButton_Click(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void TokenizingTextBoxItem_RightTapped(winrt::IInspectable const& sender, winrt::RightTappedRoutedEventArgs const& e);

		void TokenizingTextBoxItem_KeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e);

		bool IsCaretAtStart() const { return _autoSuggestTextBox && _autoSuggestTextBox.get().SelectionStart() == 0; }

		bool IsCaretAtEnd()
		{
			if (!_autoSuggestTextBox)
				return false;

			auto text = _autoSuggestTextBox.get().Text();
			auto start = _autoSuggestTextBox.get().SelectionStart();
			auto length = _autoSuggestTextBox.get().SelectionLength();

			return (start == static_cast<int>(text.size())) || (start + length == static_cast<int>(text.size()));
		}

		bool IsAllSelected()
		{
			if (!_autoSuggestTextBox)
				return false;

			auto text = _autoSuggestTextBox.get().Text();
			auto selected = _autoSuggestTextBox.get().SelectedText();

			return (!text.empty() && selected == text);
		}

		void OnApplyTemplateAutoSuggestBox(winrt::AutoSuggestBox const& box);

		void HookAutoSuggestBox();

		void UnhookAutoSuggestBox();

		winrt::IAsyncAction AutoSuggestBox_QuerySubmitted(winrt::AutoSuggestBox sender, winrt::AutoSuggestBoxQuerySubmittedEventArgs const& args);

		void AutoSuggestBox_SuggestionChosen(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxSuggestionChosenEventArgs const& args) const;

		void AutoSuggestBox_TextChanged(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxTextChangedEventArgs const& args);

		void AutoSuggestBox_PointerEntered(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e) const;

		void AutoSuggestBox_PointerExited(winrt::IInspectable const& sender, winrt::PointerRoutedEventArgs const& e) const;

		void AutoSuggestBox_LostFocus(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e) const;

		void AutoSuggestBox_GotFocus(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e) const;

		void OnASBLoaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void OnASBUnloaded(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void UnhookAutoSuggestTextBox();

		void AutoSuggestTextBox_SelectionChanging(winrt::TextBox const& sender, winrt::TextBoxSelectionChangingEventArgs const& args);

		void AutoSuggestTextBox_PreviewKeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e);

		void UpdateTokensCounter(TokenizingTextBoxItem& ttbi);

		void UpdateQueryIconVisibility();

		void DisconnectEvents();

	private:
		static constexpr std::wstring_view PART_ClearButton = L"PART_RemoveButton";

		static constexpr std::wstring_view PART_AutoSuggestBox = L"PART_AutoSuggestBox";
		static constexpr std::wstring_view PART_TokensCounter = L"PART_TokensCounter";
		static constexpr std::wstring_view QueryButton = L"QueryButton";

		tracker_ref<winrt::Button> _clearButton{ this };
		tracker_ref<winrt::AutoSuggestBox> _autoSuggestBox{ this };
		bool _isAutoSuggestBoxHooked = false;
		bool _isSelectedFocusOnFirstCharacter = false;

		bool _isSelectedFocusOnLastCharacter = false;

		winrt::event_token _buttonClickToken;

		winrt::event_token _autoSuggestBoxLoadedToken;
		winrt::event_token _autoSuggestBoxUnloadedToken;

		winrt::event_token _autoSuggestBoxQuerySubmittedToken;
		winrt::event_token _autoSuggestBoxSuggestionChosenToken;
		winrt::event_token _autoSuggestBoxTextChangedToken;
		winrt::event_token _autoSuggestBoxPointerEnteredToken;
		winrt::event_token _autoSuggestBoxPointerExitedToken;
		winrt::event_token _autoSuggestBoxPointerCanceledToken;
		winrt::event_token _autoSuggestBoxPointerCaptureLostToken;
		winrt::event_token _autoSuggestBoxGotFocusToken;
		winrt::event_token _autoSuggestBoxLostFocusToken;

		winrt::event_token _autoSuggestTextBoxPreviewKeyDownToken;
		winrt::event_token _autoSuggestTextBoxTextChangingToken;
		winrt::event_token _autoSuggestTextBoxSelectionChangedToken;
		winrt::event_token _autoSuggestTextBoxSelectionChangingToken;

		winrt::event_token _tokenItemAddedToken;
		winrt::event_token _tokenItemRemovedToken;

		winrt::weak_ref<winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox> _owner{ nullptr };

		tracker_ref<winrt::IconSourceElement> _queryIconElement{ this };
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TokenizingTextBoxItem : TokenizingTextBoxItemT<TokenizingTextBoxItem, implementation::TokenizingTextBoxItem>
	{
		TokenizingTextBoxItem()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
