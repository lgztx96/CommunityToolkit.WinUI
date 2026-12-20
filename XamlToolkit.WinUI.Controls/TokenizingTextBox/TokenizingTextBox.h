#pragma once

#include "TokenizingTextBox.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>
#include "InterspersedObservableVector.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Automation.Peers.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <functional>
#include <optional>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::System;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::ApplicationModel::DataTransfer;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Input;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
	using namespace ::winrt::Windows::UI::Core;
	using namespace ::winrt::Microsoft::UI::Input;
	using namespace ::winrt::Microsoft::UI::Dispatching;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	enum MoveDirection
	{
		Next,
		Previous
	};

	struct TokenizingTextBox : ReferenceTracker<TokenizingTextBox, TokenizingTextBoxT>
	{
		static constexpr std::wstring_view PART_NormalState = L"Normal";
		static constexpr std::wstring_view PART_PointerOverState = L"PointerOver";
		static constexpr std::wstring_view PART_FocusedState = L"Focused";
		static constexpr std::wstring_view PART_UnfocusedState = L"Unfocused";
		static constexpr std::wstring_view PART_MaxReachedState = L"MaxReachedState";

		TokenizingTextBox();

		~TokenizingTextBox();

		static void EnsureProperties();

		static bool IsShiftPressed();

		static bool IsControlPressed();

		bool PauseTokenClearOnFocus{ false };

		bool IsClearingForClick{ false };

		winrt::DependencyObject GetContainerForItemOverride() const;

		bool IsItemItsOwnContainerOverride(winrt::IInspectable const& item);

		void PrepareContainerForItemOverride(winrt::DependencyObject const& element, winrt::IInspectable const& item);

		void ClearContainerForItemOverride(winrt::DependencyObject const& element, winrt::IInspectable const& item);

		void ItemsSource_PropertyChanged(winrt::DependencyObject const& sender, winrt::DependencyProperty const& dp);

		void DisplayMemberPath_PropertyChanged(winrt::DependencyObject const& sender, winrt::DependencyProperty const& dp);

		void TokenizingTextBox_ItemClick(winrt::IInspectable const& sender, winrt::ItemClickEventArgs const& e);

		void TokenizingTextBox_PreviewKeyUp(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e);

		void OnTokenizingTextBoxPreviewKeyUp(winrt::VirtualKey key);

		void FocusPrimaryAutoSuggestBox();

		winrt::IAsyncAction TokenizingTextBox_PreviewKeyDown(winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs e);

		winrt::IAsyncOperation<bool> OnTokenizingTextBoxPreviewKeyDown(winrt::VirtualKey key);

		void OnApplyTemplate();

		void RaiseQuerySubmitted(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxQuerySubmittedEventArgs const& args);

		void RaiseSuggestionChosen(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxSuggestionChosenEventArgs const& args);

		void RaiseTextChanged(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxTextChangedEventArgs const& args);

		void AddTokenItem(winrt::IInspectable& data, bool atEnd = false);

		winrt::IAsyncAction ClearAsync();

		void UpdateCurrentTextEdit(ITokenStringContainer const& edit);

		winrt::AutomationPeer OnCreateAutomationPeer();

		static GlobalDependencyProperty AutoSuggestBoxStyleProperty;

		winrt::Style AutoSuggestBoxStyle() const
		{
			return GetValue(AutoSuggestBoxStyleProperty()).try_as<winrt::Style>();
		}
		void AutoSuggestBoxStyle(winrt::Style const& value) const { SetValue(AutoSuggestBoxStyleProperty(), value); }

		static GlobalDependencyProperty AutoSuggestBoxTextBoxStyleProperty;

		winrt::Style AutoSuggestBoxTextBoxStyle() const { return GetValue(AutoSuggestBoxTextBoxStyleProperty()).try_as<winrt::Style>(); }
		void AutoSuggestBoxTextBoxStyle(winrt::Style const& value) const { SetValue(AutoSuggestBoxTextBoxStyleProperty(), value); }

		static GlobalDependencyProperty TextMemberPathProperty;

		winrt::hstring TextMemberPath() const { return winrt::unbox_value<winrt::hstring>(GetValue(TextMemberPathProperty())); }
		void TextMemberPath(winrt::hstring const& value) const { SetValue(TextMemberPathProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty TokenItemTemplateProperty;

		winrt::DataTemplate TokenItemTemplate() const { return GetValue(TokenItemTemplateProperty()).try_as<winrt::DataTemplate>(); }
		void TokenItemTemplate(winrt::DataTemplate const& value) const { SetValue(TokenItemTemplateProperty(), value); }

		static GlobalDependencyProperty TokenItemTemplateSelectorProperty;

		winrt::DataTemplateSelector TokenItemTemplateSelector() const { return GetValue(TokenItemTemplateSelectorProperty()).try_as<winrt::DataTemplateSelector>(); }
		void TokenItemTemplateSelector(winrt::DataTemplateSelector const& value) const { SetValue(TokenItemTemplateSelectorProperty(), value); }

		static GlobalDependencyProperty TokenDelimiterProperty;

		winrt::hstring TokenDelimiter() const { return winrt::unbox_value<winrt::hstring>(GetValue(TokenDelimiterProperty())); }
		void TokenDelimiter(winrt::hstring const& value) const { SetValue(TokenDelimiterProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty TokenSpacingProperty;

		double TokenSpacing() const { return winrt::unbox_value_or(GetValue(TokenSpacingProperty()), 0.0); }
		void TokenSpacing(double value) const { SetValue(TokenSpacingProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty PlaceholderTextProperty;

		winrt::hstring PlaceholderText() const { return winrt::unbox_value<winrt::hstring>(GetValue(PlaceholderTextProperty())); }
		void PlaceholderText(winrt::hstring const& value) const { SetValue(PlaceholderTextProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty QueryIconProperty;

		winrt::IconSource QueryIcon() const { return GetValue(QueryIconProperty()).try_as<winrt::IconSource>(); }
		void QueryIcon(winrt::IconSource const& value) const { SetValue(QueryIconProperty(), value); }

		static void OnTextPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static GlobalDependencyProperty TextProperty;

		winrt::hstring Text() const { return winrt::unbox_value<winrt::hstring>(GetValue(TextProperty())); }
		void Text(winrt::hstring const& value) const { SetValue(TextProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty SuggestedItemsSourceProperty;

		winrt::IInspectable SuggestedItemsSource() const { return GetValue(SuggestedItemsSourceProperty()); }
		void SuggestedItemsSource(winrt::IInspectable const& value) const { SetValue(SuggestedItemsSourceProperty(), value); }

		static GlobalDependencyProperty SuggestedItemTemplateProperty;

		winrt::DataTemplate SuggestedItemTemplate() const { return GetValue(SuggestedItemTemplateProperty()).try_as<winrt::DataTemplate>(); }
		void SuggestedItemTemplate(winrt::DataTemplate const& value) const { SetValue(SuggestedItemTemplateProperty(), value); }

		static GlobalDependencyProperty SuggestedItemTemplateSelectorProperty;

		winrt::DataTemplateSelector SuggestedItemTemplateSelector() const { return GetValue(SuggestedItemTemplateSelectorProperty()).try_as<winrt::DataTemplateSelector>(); }
		void SuggestedItemTemplateSelector(winrt::DataTemplateSelector const& value) const { SetValue(SuggestedItemTemplateSelectorProperty(), value); }

		static GlobalDependencyProperty SuggestedItemContainerStyleProperty;

		winrt::Style SuggestedItemContainerStyle() const { return GetValue(SuggestedItemContainerStyleProperty()).try_as<winrt::Style>(); }
		void SuggestedItemContainerStyle(winrt::Style const& value) const { SetValue(SuggestedItemContainerStyleProperty(), value); }

		static GlobalDependencyProperty TabNavigateBackOnArrowProperty;

		bool TabNavigateBackOnArrow() const { return winrt::unbox_value<bool>(GetValue(TabNavigateBackOnArrowProperty())); }
		void TabNavigateBackOnArrow(bool value) const { SetValue(TabNavigateBackOnArrowProperty(), winrt::box_value(value)); }

		static void OnMaximumTokensChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnAutoSuggestBoxAppearanceChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void UpdateItemsAutoSuggestBoxAppearance(winrt::DependencyProperty const& property);

		static GlobalDependencyProperty MaximumTokensProperty;

		int32_t MaximumTokens() const { return winrt::unbox_value_or(GetValue(MaximumTokensProperty()), 0); }
		void MaximumTokens(int32_t value) const { SetValue(MaximumTokensProperty(), winrt::box_value(value)); }

		winrt::hstring SelectedTokenText() const
		{
			return PrepareSelectionForClipboard();
		}

		xtk::typed_event<winrt::AutoSuggestBox, winrt::AutoSuggestBoxTextChangedEventArgs> TextChanged{ this };

		xtk::typed_event<winrt::AutoSuggestBox, winrt::AutoSuggestBoxSuggestionChosenEventArgs> SuggestionChosen{ this };

		xtk::typed_event<winrt::AutoSuggestBox, winrt::AutoSuggestBoxQuerySubmittedEventArgs> QuerySubmitted{ this };

		winrt::event_token TokenItemAdding(winrt::TypedEventHandler<class_type, winrt::XamlToolkit::WinUI::Controls::TokenItemAddingEventArgs> const& handler);

		void TokenItemAdding(winrt::event_token const& token) noexcept;

		winrt::event_token TokenItemRemoving(winrt::TypedEventHandler<class_type, winrt::XamlToolkit::WinUI::Controls::TokenItemRemovingEventArgs> const& handler);

		void TokenItemRemoving(winrt::event_token const& token) noexcept;

		xtk::typed_event<class_type, winrt::IInspectable> TokenItemAdded{ this };

		xtk::typed_event<class_type, winrt::IInspectable> TokenItemRemoved{ this };

		void SelectAllTokensAndText();

		winrt::IAsyncAction AddTokenAsync(winrt::IInspectable data, std::optional<bool> atEnd = std::nullopt);

		bool SelectPreviousItem(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& item);

		bool SelectNextItem(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& item);

		void DeselectAllTokensAndText(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& ignoreItem = nullptr);

		winrt::IAsyncAction RemoveAllSelectedTokens();

	private:
		::event_source<winrt::TypedEventHandler<class_type, TokenItemAddingEventArgs>> _tokenItemAdding{ this };

		::event_source<winrt::TypedEventHandler<class_type, TokenItemRemovingEventArgs>> _tokenItemRemoving{ this };

		winrt::IAsyncAction TokenizingTextBox_CharacterReceived(winrt::UIElement const& sender, winrt::CharacterReceivedRoutedEventArgs const& args);

		winrt::IInspectable GetFocusedElement();

		void TokenizingTextBoxItem_GotFocus(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void TokenizingTextBoxItem_LostFocus(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		winrt::IAsyncOperation<bool> RemoveTokenAsync(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& item, winrt::IInspectable data);

		void GuardAgainstPlaceholderTextLayoutIssue();

		bool MoveFocusAndSelection(MoveDirection direction);

		winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem GetCurrentContainerItem();

		void ClearAllTextSelections(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& ignoreItem);

		bool SelectNewItem(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& item, int increment, std::function<bool(int)> const& testFunc);

		winrt::IAsyncAction TokenizingTextBoxItem_ClearAllAction(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& sender, winrt::RoutedEventArgs const& args);

		winrt::IAsyncAction TokenizingTextBoxItem_ClearClicked(winrt::XamlToolkit::WinUI::Controls::TokenizingTextBoxItem const& sender, winrt::RoutedEventArgs const& args);

		void CopySelectedToClipboard();

		winrt::hstring PrepareSelectionForClipboard() const;

	private:
		winrt::Microsoft::UI::Dispatching::DispatcherQueue _dispatcherQueue{ nullptr };
		tracker_ref<winrt::XamlToolkit::WinUI::Controls::InterspersedObservableVector> _innerItemsSource{ this };
		ITokenStringContainer _currentTextEdit{ nullptr }; // Don't update this directly outside of initialization, use UpdateCurrentTextEdit Method - in future see https://github.com/dotnet/csharplang/issues/140#issuecomment-625012514
		ITokenStringContainer _lastTextEdit{ nullptr };
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TokenizingTextBox : TokenizingTextBoxT<TokenizingTextBox, implementation::TokenizingTextBox>
	{
		TokenizingTextBox()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
