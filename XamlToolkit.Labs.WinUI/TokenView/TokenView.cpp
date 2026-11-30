#include "pch.h"
#include "winrt_module_imports.h"
#include "TokenView.h"
#if __has_include("TokenView.g.cpp")
#include "TokenView.g.cpp"
#endif
#include "../Diagnostics/ToolkitProfilerTracing.h"
#include "../ControlHelpers.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	const wil::single_threaded_property<winrt::DependencyProperty> TokenView::IsWrappedProperty =
		winrt::DependencyProperty::Register(
			L"IsWrapped",
			winrt::xaml_typename<bool>(),
			winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenView>(),
			winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
			{
				if (auto tokenView = d.template try_as<winrt::XamlToolkit::Labs::WinUI::TokenView>())
				{
					auto self = winrt::get_self<TokenView>(tokenView)->get_strong();
					auto oldValue = winrt::unbox_value<bool>(e.OldValue());
					auto newValue = winrt::unbox_value<bool>(e.NewValue());
					self->OnIsWrappedPropertyChanged(oldValue, newValue);
				}
			}));

	const wil::single_threaded_property<winrt::DependencyProperty> TokenView::CanRemoveTokensProperty =
		winrt::DependencyProperty::Register(
			L"CanRemoveTokens",
			winrt::xaml_typename<bool>(),
			winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TokenView>(),
			winrt::PropertyMetadata(winrt::box_value(false), [](auto& d, auto& e)
			{
				if (auto tokenView = d.template try_as<winrt::XamlToolkit::Labs::WinUI::TokenView>())
				{
					auto self = winrt::get_self<TokenView>(tokenView)->get_strong();
					auto oldValue = winrt::unbox_value<bool>(e.OldValue());
					auto newValue = winrt::unbox_value<bool>(e.NewValue());
					self->OnCanRemoveTokensPropertyChanged(oldValue, newValue);
				}
			}));

	TokenView::TokenView()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));

		// Container Generation Hooks
		//RegisterPropertyChangedCallback(winrt::ItemsControl::ItemsSourceProperty(), { get_weak(), &TokenView::ItemsSource_PropertyChanged });
		RegisterPropertyChangedCallback(winrt::Selector::SelectedIndexProperty(), { get_weak(), &TokenView::SelectedIndex_PropertyChanged });
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenView::~TokenView()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::Microsoft::UI::Xaml::Automation::Peers::AutomationPeer TokenView::OnCreateAutomationPeer() 
	{ 
		return winrt::make<TokenViewAutomationPeer>(*this);
	}

	bool TokenView::IsItemItsOwnContainerOverride(winrt::IInspectable const& item)
	{
		return static_cast<bool>(item.try_as<TokenItem>());
	}

	void TokenView::OnApplyTemplate()
	{
		base_type::OnApplyTemplate();
		SelectedIndex(_internalSelectedIndex);

		if (!_sizeChangedToken)
		{
			_sizeChangedToken = SizeChanged({ this, &TokenView::TokenView_SizeChanged });
		}
		
		if (_tokenViewScroller)
		{
			_tokenViewScroller.Loaded(_tokenViewScrollerLoadedToken);
		}

		_tokenViewScroller = GetTemplateChild(TokenViewScrollViewerName).try_as<winrt::ScrollViewer>();

		if (_tokenViewScroller)
		{
			_tokenViewScrollerLoadedToken = _tokenViewScroller.Loaded({ this, &TokenView::ScrollViewer_Loaded });
		}

		if (!_previewKeyDownToken) 
		{
			_previewKeyDownToken = PreviewKeyDown({ this, &TokenView::TokenView_PreviewKeyDown });
		}

		OnIsWrappedChanged();
	}

	void TokenView::PrepareContainerForItemOverride(winrt::DependencyObject const& element, winrt::IInspectable const& item)
	{
		base_type::PrepareContainerForItemOverride(element, item);

		if (auto tokenItem = element.try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>())
		{
			auto itemSelf = winrt::get_self<TokenItem>(tokenItem);

			itemSelf->Removing(itemSelf->_removingToken);
			itemSelf->_removingToken = itemSelf->Removing({ get_weak(), &TokenView::Token_Removing });

			if (itemSelf->_isRemoveableSetByView ||
				(!itemSelf->IsRemoveable() && itemSelf->ReadLocalValue(TokenItem::IsRemoveableProperty()) == winrt::DependencyProperty::UnsetValue()))
			{
				itemSelf->_isRemoveableSetByView = true;
				itemSelf->IsRemoveable(CanRemoveTokens());
			}
		}
	}

	void TokenView::ClearContainerForItemOverride(winrt::DependencyObject const& element, winrt::IInspectable const& item)
	{
		base_type::ClearContainerForItemOverride(element, item);

		if (auto tokenItem = element.try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>())
		{
			auto itemSelf = winrt::get_self<TokenItem>(tokenItem);

			itemSelf->Removing(itemSelf->_removingToken);
			itemSelf->_removingToken = {};

			if (itemSelf->_isRemoveableSetByView)
			{
				itemSelf->_isRemoveableSetByView = false;
				itemSelf->ClearValue(TokenItem::IsRemoveableProperty());
			}
		}
	}

	void TokenView::OnIsWrappedPropertyChanged([[maybe_unused]] bool oldValue, [[maybe_unused]] bool newValue)
	{
		OnIsWrappedChanged();
	}

	void TokenView::OnCanRemoveTokensPropertyChanged([[maybe_unused]] bool oldValue, [[maybe_unused]] bool newValue)
	{
		OnCanRemoveTokensChanged();
	}

	bool TokenView::RemoveItem()
	{
		if (auto currentContainerItem = GetCurrentContainerItem().try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>();
			currentContainerItem && currentContainerItem.IsRemoveable())
		{
			uint32_t index;
			auto items = Items();
			if (items.IndexOf(currentContainerItem, index))
			{
				items.RemoveAt(index);
				return true;
			}
		}

		return false;
	}

	void TokenView::UpdateScrollButtonsVisibility()
	{
		if (_tokenViewScrollForwardButton && _tokenViewScroller)
		{
			if (_tokenViewScroller.ScrollableWidth() > 0)
			{
				_tokenViewScrollForwardButton.Visibility(winrt::Visibility::Visible);
			}
			else
			{
				_tokenViewScrollForwardButton.Visibility(winrt::Visibility::Collapsed);
			}
		}
	}

	winrt::XamlToolkit::Labs::WinUI::TokenItem TokenView::GetCurrentContainerItem()
	{
		if (ControlHelpers::IsXamlRootAvailable() && XamlRoot())
		{
			return winrt::FocusManager::GetFocusedElement(XamlRoot()).try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>();
		}
		else
		{
			return winrt::FocusManager::GetFocusedElement().try_as<winrt::XamlToolkit::Labs::WinUI::TokenItem>();
		}
	}

	void TokenView::SelectedIndex_PropertyChanged([[maybe_unused]] winrt::DependencyObject const& sender, [[maybe_unused]] winrt::DependencyProperty const& dp)
	{
		// This is a workaround for https://github.com/microsoft/microsoft-ui-xaml/issues/8257
		if (_internalSelectedIndex == -1 && SelectedIndex() > -1)
		{
			// We catch the correct SelectedIndex and save it.
			_internalSelectedIndex = SelectedIndex();
		}
	}
}
