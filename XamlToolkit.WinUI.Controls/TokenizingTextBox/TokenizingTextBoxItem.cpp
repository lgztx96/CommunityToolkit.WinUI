#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TokenizingTextBoxItem.h"
#if __has_include("TokenizingTextBoxItem.g.cpp")
#include "TokenizingTextBoxItem.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include <xtk/DependencyObjectExtensions.h>
#include <xtk/FrameworkElementExtensions.h>
#include "TokenizingTextBox.h"
#include "StringExtensions.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	static inline winrt::com_ptr<implementation::TokenizingTextBox> OwnerAsImpl(
		winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox const& value)
	{
		if (value)
		{
			return winrt::get_self<implementation::TokenizingTextBox>(value)->get_strong();
		}
		
		return nullptr;
	}

	GlobalDependencyProperty TokenizingTextBoxItem::ClearButtonStyleProperty{ nullptr };

	TokenizingTextBoxItem::TokenizingTextBoxItem()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));

		// TODO: only add these if token?
		RightTapped({ this, &TokenizingTextBoxItem::TokenizingTextBoxItem_RightTapped });
		KeyDown({ this, &TokenizingTextBoxItem::TokenizingTextBoxItem_KeyDown });
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenizingTextBoxItem::~TokenizingTextBoxItem()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::fire_and_forget TokenizingTextBoxItem::final_release(std::unique_ptr<TokenizingTextBoxItem> self)
	{
		try
		{
			co_await wil::resume_foreground(self->DispatcherQueue());
			self->DisconnectEvents();
		}
		catch (winrt::hresult_error const& e)
		{
			if (e.code() != RPC_E_WRONG_THREAD)
			{
				throw;
			}
		}
	}

	void TokenizingTextBoxItem::OnApplyTemplate()
	{
		base_type::OnApplyTemplate();

		if (auto suggestbox = GetTemplateChild(PART_AutoSuggestBox).try_as<winrt::AutoSuggestBox>())
		{
			OnApplyTemplateAutoSuggestBox(suggestbox);
		}

		if (_clearButton)
		{
			_clearButton.get().Click(_buttonClickToken);
		}

		_clearButton = GetTemplateChild(PART_ClearButton).try_as<winrt::Button>();

		if (_clearButton)
		{
			_buttonClickToken = _clearButton.get().Click({ get_weak(), &TokenizingTextBoxItem::ClearButton_Click });
		}
	}

	void TokenizingTextBoxItem::ClearButton_Click([[maybe_unused]] winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e)
	{
		ClearClicked.invoke(*this, e);
	}

	void TokenizingTextBoxItem::TokenizingTextBoxItem_RightTapped([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RightTappedRoutedEventArgs const& e)
	{
		ContextFlyout().ShowAt(*this);
	}

	void TokenizingTextBoxItem::TokenizingTextBoxItem_KeyDown([[maybe_unused]] winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e)
	{
		if (!(Content().try_as<ITokenStringContainer>()))
		{
			// We only want to 'remove' our token if we're not a textbox.
			switch (e.Key())
			{
			case winrt::VirtualKey::Back:
			case winrt::VirtualKey::Delete:
			{
				ClearAllAction.invoke(*this, e);
				break;
			}
			default:
				break;
			}
		}
	}

	void TokenizingTextBoxItem::OnApplyTemplateAutoSuggestBox(winrt::AutoSuggestBox const& box)
	{
		if (_autoSuggestBox)
		{
			_autoSuggestBox.get().Loaded(_autoSuggestBoxLoadedToken);
			_autoSuggestBox.get().Unloaded(_autoSuggestBoxUnloadedToken);

			UnhookAutoSuggestBox();
			UnhookAutoSuggestTextBox();

			// Remove any previous QueryIcon
			_autoSuggestBox.get().QueryIcon(nullptr);
		}

		_autoSuggestBox = box;

		if (_autoSuggestBox)
		{
			_autoSuggestBoxLoadedToken = _autoSuggestBox.get().Loaded({ this, &TokenizingTextBoxItem::OnASBLoaded });
			_autoSuggestBoxUnloadedToken = _autoSuggestBox.get().Unloaded({ this, &TokenizingTextBoxItem::OnASBUnloaded });

			HookAutoSuggestBox();

			// Setup a binding to the QueryIcon of the Parent if we're the last box.
			if (auto str = Content().try_as<ITokenStringContainer>())
			{
				// We need to set our initial text in all cases.
				_autoSuggestBox.get().Text(str.Text());
			}

			// The template doesn't bind the owner's appearance onto the AutoSuggestBox: push it in code.
			UpdateAutoSuggestBoxAppearance();
		}
	}

	void TokenizingTextBoxItem::HookAutoSuggestBox()
	{
		auto autoSuggestBox = _autoSuggestBox.safe_get();
		if (!autoSuggestBox || _isAutoSuggestBoxHooked)
		{
			return;
		}

		_isAutoSuggestBoxHooked = true;

		_autoSuggestBoxQuerySubmittedToken = autoSuggestBox.QuerySubmitted({ this, &TokenizingTextBoxItem::AutoSuggestBox_QuerySubmitted });
		_autoSuggestBoxSuggestionChosenToken = autoSuggestBox.SuggestionChosen({ this, &TokenizingTextBoxItem::AutoSuggestBox_SuggestionChosen });
		_autoSuggestBoxTextChangedToken = autoSuggestBox.TextChanged({ this, &TokenizingTextBoxItem::AutoSuggestBox_TextChanged });
		_autoSuggestBoxPointerEnteredToken = autoSuggestBox.PointerEntered({ this, &TokenizingTextBoxItem::AutoSuggestBox_PointerEntered });
		_autoSuggestBoxPointerExitedToken = autoSuggestBox.PointerExited({ this, &TokenizingTextBoxItem::AutoSuggestBox_PointerExited });
		_autoSuggestBoxPointerCanceledToken = autoSuggestBox.PointerCanceled({ this, &TokenizingTextBoxItem::AutoSuggestBox_PointerExited });
		_autoSuggestBoxPointerCaptureLostToken = autoSuggestBox.PointerCaptureLost({ this, &TokenizingTextBoxItem::AutoSuggestBox_PointerExited });
		_autoSuggestBoxGotFocusToken = autoSuggestBox.GotFocus({ this, &TokenizingTextBoxItem::AutoSuggestBox_GotFocus });
		_autoSuggestBoxLostFocusToken = autoSuggestBox.LostFocus({ this, &TokenizingTextBoxItem::AutoSuggestBox_LostFocus });
	}

	void TokenizingTextBoxItem::UnhookAutoSuggestBox()
	{
		auto autoSuggestBox = _autoSuggestBox.safe_get();
		if (!autoSuggestBox || !_isAutoSuggestBoxHooked)
		{
			return;
		}

		_isAutoSuggestBoxHooked = false;

		autoSuggestBox.QuerySubmitted(_autoSuggestBoxQuerySubmittedToken);
		autoSuggestBox.SuggestionChosen(_autoSuggestBoxSuggestionChosenToken);
		autoSuggestBox.TextChanged(_autoSuggestBoxTextChangedToken);
		autoSuggestBox.PointerEntered(_autoSuggestBoxPointerEnteredToken);
		autoSuggestBox.PointerExited(_autoSuggestBoxPointerExitedToken);
		autoSuggestBox.PointerCanceled(_autoSuggestBoxPointerCanceledToken);
		autoSuggestBox.PointerCaptureLost(_autoSuggestBoxPointerCaptureLostToken);
		autoSuggestBox.GotFocus(_autoSuggestBoxGotFocusToken);
		autoSuggestBox.LostFocus(_autoSuggestBoxLostFocusToken);

		_autoSuggestBoxQuerySubmittedToken = {};
		_autoSuggestBoxSuggestionChosenToken = {};
		_autoSuggestBoxTextChangedToken = {};
		_autoSuggestBoxPointerEnteredToken = {};
		_autoSuggestBoxPointerExitedToken = {};
		_autoSuggestBoxPointerCanceledToken = {};
		_autoSuggestBoxPointerCaptureLostToken = {};
		_autoSuggestBoxGotFocusToken = {};
		_autoSuggestBoxLostFocusToken = {};
	}

	void TokenizingTextBoxItem::UpdateAutoSuggestBoxAppearance()
	{
		for (const auto& property : {
				 TokenizingTextBox::AutoSuggestBoxStyleProperty(),
				 winrt::ItemsControl::DisplayMemberPathProperty(),
				 TokenizingTextBox::SuggestedItemTemplateProperty(),
				 TokenizingTextBox::SuggestedItemsSourceProperty(),
				 TokenizingTextBox::PlaceholderTextProperty(),
				 TokenizingTextBox::TextMemberPathProperty(),
				 TokenizingTextBox::QueryIconProperty() })
		{
			UpdateAutoSuggestBoxAppearance(property);
		}
	}

	void TokenizingTextBoxItem::UpdateAutoSuggestBoxAppearance(winrt::DependencyProperty const& property)
	{
		if (!_autoSuggestBox)
		{
			return;
		}

		auto owner = Owner();
		if (!owner)
		{
			return;
		}

		if (property == TokenizingTextBox::AutoSuggestBoxStyleProperty())
		{
			_autoSuggestBox.get().Style(owner.AutoSuggestBoxStyle());
		}

		if (property == winrt::ItemsControl::DisplayMemberPathProperty())
		{
			_autoSuggestBox.get().DisplayMemberPath(owner.DisplayMemberPath());
		}

		if (property == TokenizingTextBox::SuggestedItemTemplateProperty())
		{
			_autoSuggestBox.get().ItemTemplate(owner.SuggestedItemTemplate());
		}

		if (property == TokenizingTextBox::SuggestedItemsSourceProperty())
		{
			_autoSuggestBox.get().ItemsSource(owner.SuggestedItemsSource());
		}

		if (property == TokenizingTextBox::PlaceholderTextProperty())
		{
			_autoSuggestBox.get().PlaceholderText(owner.PlaceholderText());
		}

		if (property == TokenizingTextBox::TextMemberPathProperty())
		{
			_autoSuggestBox.get().TextMemberPath(owner.TextMemberPath());
		}

		// Only the last textbox mimics the owner's autosuggestbox look.
		if (property == TokenizingTextBox::QueryIconProperty())
		{
			if (auto str = Content().try_as<ITokenStringContainer>(); str && str.IsLast())
			{
				auto queryIcon = owner.QueryIcon();

				// Workaround for https://github.com/microsoft/microsoft-ui-xaml/issues/2568
				if (auto fis = queryIcon.try_as<FontIconSource>(); fis &&
																   fis.ReadLocalValue(winrt::FontIconSource::FontSizeProperty()) == winrt::DependencyProperty::UnsetValue())
				{
					// This can be expensive, could we optimize?
					// Also, this is changing the FontSize on the IconSource (which could be shared?)
					if (auto value = FrameworkElementEx::TryFindResource(owner, winrt::box_value(L"TokenizingTextBoxIconFontSize")))
					{
						fis.FontSize(winrt::unbox_value_or<double>(value, 16));
					}
				}

				if (queryIcon)
				{
					// Keep one IconSourceElement and update its IconSource, so re-applying leaves
					// the AutoSuggestBox's QueryIcon unchanged.
					if (!_queryIconElement)
					{
						_queryIconElement = winrt::IconSourceElement();
					}

					_queryIconElement.get().IconSource(queryIcon);
					_autoSuggestBox.get().QueryIcon(_queryIconElement);
				}
				else
				{
					_autoSuggestBox.get().QueryIcon(nullptr);
				}
			}
		}
	}

	winrt::IAsyncAction TokenizingTextBoxItem::AutoSuggestBox_QuerySubmitted(winrt::AutoSuggestBox sender, winrt::AutoSuggestBoxQuerySubmittedEventArgs const& args)
	{
		auto owner = OwnerAsImpl(Owner());
		if (!owner)
		{
			co_return;
		}
		owner->RaiseQuerySubmitted(sender, args);

		winrt::IInspectable chosenItem{ nullptr };
		if (auto chosenSuggestion = args.ChosenSuggestion())
		{
			chosenItem = chosenSuggestion;
		}
		else
		{
			const auto queryText = args.QueryText();
			if (!IsNullOrWhiteSpace(queryText))
			{
				chosenItem = winrt::box_value(queryText);
			}
		}

		if (chosenItem)
		{
			co_await owner->AddTokenAsync(chosenItem); // TODO: Need to pass index?
			sender.Text(L"");
			owner->Text(L"");
			sender.Focus(winrt::FocusState::Programmatic);
		}
	}

	void TokenizingTextBoxItem::AutoSuggestBox_SuggestionChosen(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxSuggestionChosenEventArgs const& args) const
	{
		auto owner = OwnerAsImpl(Owner());
		if (!owner)
		{
			return;
		}
		owner->RaiseSuggestionChosen(sender, args);
	}

	// Called to update text by link:TokenizingTextBox.Properties.cs:TextPropertyChanged
	void TokenizingTextBoxItem::TokenizingTextBoxItem::UpdateText(winrt::hstring const& text)
	{
		if (_autoSuggestBox)
		{
			_autoSuggestBox.get().Text(text);
		}
		else
		{
			auto waitForLoadToken = std::make_shared<winrt::event_token>();
			auto WaitForLoad = [weakRef(get_weak()), text, waitForLoadToken]([[maybe_unused]] winrt::IInspectable const& s, [[maybe_unused]] winrt::RoutedEventArgs const& args)
			{
				if (auto tbRef = weakRef.get())
				{
					if (tbRef->_autoSuggestTextBox)
					{
						tbRef->_autoSuggestTextBox.get().Text(text);
					}

					tbRef->AutoSuggestTextBoxLoaded(*waitForLoadToken);
				}
			};

			*waitForLoadToken = AutoSuggestTextBoxLoaded(WaitForLoad);
		}
	}

	void TokenizingTextBoxItem::AutoSuggestBox_TextChanged(winrt::AutoSuggestBox const& sender, winrt::AutoSuggestBoxTextChangedEventArgs const& args)
	{
		auto text = sender.Text();
		auto owner = OwnerAsImpl(Owner());
		if (!owner)
		{
			return;
		}

		if (text != owner->Text())
		{
			owner->Text(text); // Update parent text property, if different
		}

		// Override our programmatic manipulation as we're redirecting input for the user
		if (UseCharacterAsUser())
		{
			UseCharacterAsUser = false;

			args.Reason(winrt::AutoSuggestionBoxTextChangeReason::UserInput);
		}

		owner->RaiseTextChanged(sender, args);

		auto trimed = Trim(text);

		// Look for Token Delimiters to create new tokens when text changes.
		const auto tokenDelimiter = owner->TokenDelimiter();
		if (!tokenDelimiter.empty() && trimed.contains(tokenDelimiter))
		{
			bool lastDelimited = trimed.back() == tokenDelimiter[0];

			auto tokens = Split(trimed, std::wstring_view(tokenDelimiter)) | std::ranges::to<std::vector>();

			int numberToProcess = lastDelimited ? static_cast<int>(tokens.size()) : static_cast<int>(tokens.size()) - 1;
			for (int position = 0; position < numberToProcess; position++)
			{
				auto token = tokens[position];
				token = Trim(token);
				if (!token.empty())
				{
					winrt::hstring tokenStr{ token };
					owner->AddTokenAsync(winrt::box_value(tokenStr)); //// TODO: Pass Index?
				}
			}

			if (lastDelimited)
			{
				sender.Text(L"");
			}
			else
			{
				sender.Text(Trim(tokens.back()));
			}
		}
	}

	void TokenizingTextBoxItem::AutoSuggestBox_PointerEntered([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e) const
	{
		winrt::VisualStateManager::GoToState(Owner(), TokenizingTextBox::PART_PointerOverState, true);
	}

	void TokenizingTextBoxItem::AutoSuggestBox_PointerExited([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e) const
	{
		winrt::VisualStateManager::GoToState(Owner(), TokenizingTextBox::PART_NormalState, true);
	}

	void TokenizingTextBoxItem::AutoSuggestBox_LostFocus([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e) const
	{
		winrt::VisualStateManager::GoToState(Owner(), TokenizingTextBox::PART_UnfocusedState, true);
	}

	void TokenizingTextBoxItem::AutoSuggestBox_GotFocus([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e) const
	{
		auto owner = OwnerAsImpl(Owner());
		if (!owner)
		{
			return;
		}

		// Verify if the usual behavior of clearing token selection is required
		if (owner->PauseTokenClearOnFocus == false && !TokenizingTextBox::IsShiftPressed())
		{
			// Clear any selected tokens
			ListViewExtensions::DeselectAll(*owner);
		}

		owner->PauseTokenClearOnFocus = false;

		winrt::VisualStateManager::GoToState(*owner, TokenizingTextBox::PART_FocusedState, true);
	}

	void TokenizingTextBoxItem::OnASBLoaded([[maybe_unused]] winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e)
	{
		// The handlers are removed when the box is unloaded, so put them back when it enters the tree again
		HookAutoSuggestBox();

		UpdateAutoSuggestBoxAppearance();
		UpdateQueryIconVisibility();
		UpdateTokensCounter(*this);

		// Local function for Selection changed
		auto AutoSuggestTextBox_SelectionChanged = [this]([[maybe_unused]] winrt::IInspectable const& box, [[maybe_unused]] winrt::RoutedEventArgs const& args)
		{
			auto owner = OwnerAsImpl(Owner());
			if (!owner)
			{
				return;
			}
			if (!(IsAllSelected() || TokenizingTextBox::IsShiftPressed() || owner->IsClearingForClick))
			{
				owner->DeselectAllTokensAndText(*this);
			}

			// Ensure flag is always reset
			owner->IsClearingForClick = false;
		};

		// local function for clearing selection on interaction with text box
		auto AutoSuggestTextBox_TextChangingAsync = [this]([[maybe_unused]] winrt::TextBox const& o, [[maybe_unused]] winrt::TextBoxTextChangingEventArgs const& args) -> winrt::IAsyncAction
		{
			auto owner = OwnerAsImpl(Owner());
			if (!owner)
			{
				co_return;
			}
			// remove any selected tokens.
			if (owner->SelectedItems().Size() > 1)
			{
				co_await owner->RemoveAllSelectedTokens();
			}
		};

		UnhookAutoSuggestTextBox();

		_autoSuggestTextBox = DependencyObjectEx::FindDescendant<winrt::TextBox>(_autoSuggestBox);

		if (_autoSuggestTextBox)
		{
			_autoSuggestTextBoxPreviewKeyDownToken = _autoSuggestTextBox.get().PreviewKeyDown({ this, &TokenizingTextBoxItem::AutoSuggestTextBox_PreviewKeyDown });
			_autoSuggestTextBoxTextChangingToken = _autoSuggestTextBox.get().TextChanging(AutoSuggestTextBox_TextChangingAsync);
			_autoSuggestTextBoxSelectionChangedToken = _autoSuggestTextBox.get().SelectionChanged(AutoSuggestTextBox_SelectionChanged);
			_autoSuggestTextBoxSelectionChangingToken = _autoSuggestTextBox.get().SelectionChanging({ this, &TokenizingTextBoxItem::AutoSuggestTextBox_SelectionChanging });

			AutoSuggestTextBoxLoaded.invoke(*this, e);
		}
	}

	void TokenizingTextBoxItem::OnASBUnloaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		// Events of the inner controls can still be raised by WinUI after the box has left the tree (for instance
		// a pending 'TextChanged'). By then the item might be unreachable, so stop listening to them.
		UnhookAutoSuggestBox();
		UnhookAutoSuggestTextBox();

		// 'Unloaded' is raised asynchronously, so it can arrive after the box was already added to the tree again
		// (and 'Loaded' already ran). If that's the case, there will be no other 'Loaded' to hook the handlers back.
		std::ignore = DispatcherQueue().TryEnqueue(winrt::Microsoft::UI::Dispatching::DispatcherQueuePriority::Normal, [weakThis = get_weak()]()
		{
			if (auto strongThis = weakThis.get())
			{
				if (auto autoSuggestBox = strongThis->_autoSuggestBox.safe_get(); autoSuggestBox && autoSuggestBox.IsLoaded())
				{
					strongThis->OnASBLoaded(autoSuggestBox, winrt::RoutedEventArgs{});
				}
			}
		});
	}

	void TokenizingTextBoxItem::UnhookAutoSuggestTextBox()
	{
		if (auto autoSuggestTextBox = _autoSuggestTextBox.safe_get())
		{
			autoSuggestTextBox.PreviewKeyDown(_autoSuggestTextBoxPreviewKeyDownToken);
			autoSuggestTextBox.TextChanging(_autoSuggestTextBoxTextChangingToken);
			autoSuggestTextBox.SelectionChanged(_autoSuggestTextBoxSelectionChangedToken);
			autoSuggestTextBox.SelectionChanging(_autoSuggestTextBoxSelectionChangingToken);
		}

		_autoSuggestTextBoxPreviewKeyDownToken = {};
		_autoSuggestTextBoxTextChangingToken = {};
		_autoSuggestTextBoxSelectionChangedToken = {};
		_autoSuggestTextBoxSelectionChangingToken = {};
	}

	void TokenizingTextBoxItem::AutoSuggestTextBox_SelectionChanging([[maybe_unused]] winrt::TextBox const& sender, winrt::TextBoxSelectionChangingEventArgs const& args)
	{
		const auto argsSelectionStart = args.SelectionStart();
		const auto argsSelectionLength = args.SelectionLength();
		const auto currentSelectionStart = _autoSuggestTextBox.get().SelectionStart();
		const auto currentSelectionLength = _autoSuggestTextBox.get().SelectionLength();
		const auto textLength = static_cast<int>(_autoSuggestTextBox.get().Text().size());

		_isSelectedFocusOnFirstCharacter = argsSelectionLength > 0 && argsSelectionStart == 0 && currentSelectionStart > 0;
		_isSelectedFocusOnLastCharacter =
			//// see if we are NOW on the last character.
			//// test if the new selection includes the last character, and the current selection doesn't
			(argsSelectionStart + argsSelectionLength == textLength) &&
			(currentSelectionStart + currentSelectionLength != textLength);
	}

	void TokenizingTextBoxItem::AutoSuggestTextBox_PreviewKeyDown([[maybe_unused]] winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e)
	{
		const auto key = e.Key();
		if (IsCaretAtStart() && (key == winrt::VirtualKey::Back || key == winrt::VirtualKey::Left))
		{
			// if the back key is pressed and there is any selection in the text box then the text box can handle it
			if ((key == winrt::VirtualKey::Left && _isSelectedFocusOnFirstCharacter) ||
				_autoSuggestTextBox.get().SelectionLength() == 0)
			{
				auto owner = OwnerAsImpl(Owner());
				if (!owner)
				{
					return;
				}
				if (owner->SelectPreviousItem(*this))
				{
					if (!TokenizingTextBox::IsShiftPressed())
					{
						// Clear any text box selection
						_autoSuggestTextBox.get().SelectionLength(0);
					}

					e.Handled(true);
				}
			}
		}
		else if (IsCaretAtEnd() && key == winrt::VirtualKey::Right)
		{
			// if the back key is pressed and there is any selection in the text box then the text box can handle it
			if (_isSelectedFocusOnLastCharacter || _autoSuggestTextBox.get().SelectionLength() == 0)
			{
				auto owner = OwnerAsImpl(Owner());
				if (!owner)
				{
					return;
				}
				if (owner->SelectNextItem(*this))
				{
					if (!TokenizingTextBox::IsShiftPressed())
					{
						// Clear any text box selection
						_autoSuggestTextBox.get().SelectionLength(0);
					}

					e.Handled(true);
				}
			}
		}
		else if (key == winrt::VirtualKey::A && TokenizingTextBox::IsControlPressed())
		{
			auto owner = OwnerAsImpl(Owner());
			if (!owner)
			{
				return;
			}
			// Need to provide this shortcut from the textbox only, as ListViewBase will do it for us on token.
			owner->SelectAllTokensAndText();
		}
	}

	void TokenizingTextBoxItem::UpdateTokensCounter(TokenizingTextBoxItem& ttbi)
	{
		if (auto maxTokensCounter = DependencyObjectEx::FindDescendant(_autoSuggestBox, PART_TokensCounter).try_as<winrt::TextBlock>())
		{
			auto owner = ttbi.Owner();
			auto OnTokenCountChanged = [=, this](winrt::XamlToolkit::WinUI::Controls::TokenizingTextBox const& ttb,
												 [[maybe_unused]] winrt::IInspectable const& value = nullptr)
			{
				if (auto itemsSource = ttb.ItemsSource().try_as<winrt::XamlToolkit::WinUI::Controls::InterspersedObservableVector>())
				{
					auto currentTokens = itemsSource.ItemsSource().Size();
					auto maxTokens = ttb.MaximumTokens();

					maxTokensCounter.Text(winrt::format(L"{}/{}", currentTokens, maxTokens));
					maxTokensCounter.Visibility(winrt::Visibility::Visible);

					if (auto textBox = DependencyObjectEx::FindDescendant<winrt::TextBox>(_autoSuggestBox))
					{
						winrt::VisualStateManager::GoToState(textBox,
															 static_cast<int>(currentTokens) >= maxTokens
																 ? TokenizingTextBox::PART_MaxReachedState
																 : L"Default",
															 false);
					}
				}
			};

			if (owner)
			{
				owner.TokenItemAdded(ttbi._tokenItemAddedToken);
				owner.TokenItemRemoved(ttbi._tokenItemRemovedToken);
			}

			if (auto str = Content().try_as<ITokenStringContainer>();
				str && str.IsLast() && owner && owner.ReadLocalValue(TokenizingTextBox::MaximumTokensProperty()) != winrt::DependencyProperty::UnsetValue())
			{
				ttbi._tokenItemAddedToken = owner.TokenItemAdded(OnTokenCountChanged);
				ttbi._tokenItemRemovedToken = owner.TokenItemRemoved(OnTokenCountChanged);
				OnTokenCountChanged(owner);
			}
			else
			{
				maxTokensCounter.Visibility(winrt::Visibility::Collapsed);
				maxTokensCounter.Text(L"");
			}
		}
	}

	void TokenizingTextBoxItem::UpdateQueryIconVisibility()
	{
		if (auto queryButton = DependencyObjectEx::FindDescendant(_autoSuggestBox, QueryButton).try_as<winrt::Button>())
		{
			if (const auto owner = Owner(); owner && owner.QueryIcon())
			{
				queryButton.Visibility(winrt::Visibility::Visible);
			}
			else
			{
				queryButton.Visibility(winrt::Visibility::Collapsed);
			}
		}
	}

	void TokenizingTextBoxItem::DisconnectEvents()
	{
		if (auto clearButton = _clearButton.safe_get())
		{
			clearButton.Click(_buttonClickToken);
		}

		if (auto autoSuggestBox = _autoSuggestBox.safe_get())
		{
			autoSuggestBox.Loaded(_autoSuggestBoxLoadedToken);
			autoSuggestBox.Unloaded(_autoSuggestBoxUnloadedToken);
		}

		UnhookAutoSuggestBox();
		UnhookAutoSuggestTextBox();

		if (const auto owner = Owner())
		{
			owner.TokenItemAdded(_tokenItemAddedToken);
			owner.TokenItemRemoved(_tokenItemRemovedToken);
		}
	}
}
