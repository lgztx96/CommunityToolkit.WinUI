#include "pch.h"
#include "winrt_module_imports.h"
#include "../XamlToolkit.WinUI/common.h"
#include "TokenItemRemovingEventArgs.h"
#include "TokenView.h"

namespace winrt
{
    using namespace XamlToolkit::WinUI;
    using namespace Microsoft::UI::Xaml;
    using namespace Windows::System;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
    void TokenView::TokenView_SizeChanged([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::SizeChangedEventArgs const& e)
    {
        UpdateScrollButtonsVisibility();
    }

    void TokenView::ScrollTabBackButton_Click([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        if (_tokenViewScroller)
        {
            _tokenViewScroller.ChangeView(_tokenViewScroller.HorizontalOffset() - _tokenViewScroller.ViewportWidth(), nullptr, nullptr);
        }
    }

    void TokenView::ScrollTabForwardButton_Click([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        if (_tokenViewScroller)
        {
            _tokenViewScroller.ChangeView(_tokenViewScroller.HorizontalOffset() + _tokenViewScroller.ViewportWidth(), nullptr, nullptr);
        }
    }

    void TokenView::TokenViewScroller_ViewChanging([[maybe_unused]] winrt::IInspectable const& sender, winrt::ScrollViewerViewChangingEventArgs const& e)
    {
        const auto finalView = e.FinalView();
        const auto horizontalOffset = finalView.HorizontalOffset();
        if (_tokenViewScrollBackButton)
        {
            if (horizontalOffset < 1)
            {
                _tokenViewScrollBackButton.Visibility(winrt::Visibility::Collapsed);
            }
            else if (horizontalOffset > 1)
            {
                _tokenViewScrollBackButton.Visibility(winrt::Visibility::Visible);
            }
        }

        if (_tokenViewScrollForwardButton)
        {
            if (_tokenViewScroller)
            {
                const auto scrollableWidth = _tokenViewScroller.ScrollableWidth();
                if (horizontalOffset > scrollableWidth - 1)
                {
                    _tokenViewScrollForwardButton.Visibility(winrt::Visibility::Collapsed);
                }
                else if (horizontalOffset < scrollableWidth - 1)
                {
                    _tokenViewScrollForwardButton.Visibility(winrt::Visibility::Visible);
                }
            }
        }
    }

    void TokenView::ScrollViewer_Loaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
    {
        if (_tokenViewScroller)
        {
			_tokenViewScroller.Loaded(_tokenViewScrollerLoadedToken);
			_tokenViewScroller.ViewChanging(_scrollViewChangingClickToken);
        }

        if (_tokenViewScrollBackButton)
        {
			_tokenViewScrollBackButton.Click(_scrollBackButtonClickToken);
        }

        if (_tokenViewScrollForwardButton)
        {
			_tokenViewScrollForwardButton.Click(_scrollForwardButtonClickToken);
        }

        if (_tokenViewScroller)
        {
            _scrollViewChangingClickToken = _tokenViewScroller.ViewChanging({ get_weak(), &TokenView::TokenViewScroller_ViewChanging });
            _tokenViewScrollBackButton = winrt::DependencyObjectEx::FindDescendant(_tokenViewScroller, TokenViewScrollBackButtonName).try_as<winrt::ButtonBase>();
            _tokenViewScrollForwardButton = winrt::DependencyObjectEx::FindDescendant(_tokenViewScroller, TokenViewScrollForwardButtonName).try_as<winrt::ButtonBase>();
        }

        if (_tokenViewScrollBackButton)
        {
            _scrollBackButtonClickToken = _tokenViewScrollBackButton.Click({ get_weak(), &TokenView::ScrollTabBackButton_Click });
        }

        if (_tokenViewScrollForwardButton)
        {
            _scrollForwardButtonClickToken = _tokenViewScrollForwardButton.Click({ get_weak(), &TokenView::ScrollTabForwardButton_Click });
        }

        UpdateScrollButtonsVisibility();
    }

    void TokenView::Token_Removing([[maybe_unused]] winrt::IInspectable const& sender, winrt::XamlToolkit::Labs::WinUI::TokenItemRemovingEventArgs const& e)
    {
        const auto tokenItem = e.TokenItem();
        if (auto item = ItemFromContainer(tokenItem))
        {
            auto args = winrt::make_self<TokenItemRemovingEventArgs>(item, tokenItem);
            TokenItemRemoving.invoke(*this, *args);

            if (auto itemsSource = ItemsSource().try_as<winrt::IVector<winrt::IInspectable>>())
            {
                uint32_t index;
                if (itemsSource.IndexOf(item, index))
                {
                    itemsSource.RemoveAt(index);
                }
            }
            else
            {
                if (_tokenViewScroller)
                {
                    _tokenViewScroller.UpdateLayout();
                }

                if (auto items = Items())
                {
                    uint32_t index;
                    if (items.IndexOf(item, index))
                    {
                        items.RemoveAt(index);
                    }
                }
            }
        }

        UpdateScrollButtonsVisibility();
    }

    void TokenView::OnIsWrappedChanged()
    {
        if (_tokenViewScroller)
        {
            if (IsWrapped())
            {
                _tokenViewScroller.HorizontalScrollBarVisibility(winrt::ScrollBarVisibility::Disabled);
            }
            else
            {
                _tokenViewScroller.HorizontalScrollBarVisibility(winrt::ScrollBarVisibility::Hidden);
            }
        }
    }

    void TokenView::OnCanRemoveTokensChanged()
    {
        const auto items = Items();

        for (int32_t i = 0; i < static_cast<int32_t>(items.Size()); ++i)
        {
            if (auto tokenItem = ContainerFromIndex(i).try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>())
            {
                auto itemSelf = winrt::get_self<TokenItem>(tokenItem);

                if (itemSelf->_isRemoveableSetByView)
                {
                    itemSelf->IsRemoveable(CanRemoveTokens());
                }
            }
        }
    }

    void TokenView::TokenView_PreviewKeyDown([[maybe_unused]] winrt::IInspectable const& sender, winrt::KeyRoutedEventArgs const& e)
    {
        switch (e.Key())
        {
            case winrt::VirtualKey::Left: e.Handled(MoveFocus(MoveDirection::Previous)); break;
            case winrt::VirtualKey::Right: e.Handled(MoveFocus(MoveDirection::Next)); break;
            case winrt::VirtualKey::Back:
            case winrt::VirtualKey::Delete: e.Handled(RemoveItem()); break;
        }
    }
}
