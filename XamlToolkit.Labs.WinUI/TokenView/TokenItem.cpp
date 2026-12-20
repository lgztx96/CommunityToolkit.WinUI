#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TokenItem.h"
#if __has_include("TokenItem.g.cpp")
#include "TokenItem.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "TokenItemRemovingEventArgs.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	GlobalDependencyProperty TokenItem::IsRemoveableProperty{ nullptr };

	GlobalDependencyProperty TokenItem::IconProperty{ nullptr };

	TokenItem::TokenItem()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	TokenItem::~TokenItem()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void TokenItem::OnApplyTemplate()
	{
		base_type::OnApplyTemplate();

		if (_tokenItemRemoveButton)
		{
			_tokenItemRemoveButton.get().Click(_removeButtonClickToken);
			_removeButtonClickToken.value = 0;
		}

		_tokenItemRemoveButton = GetTemplateChild(TokenItemRemoveButtonName).try_as<winrt::ButtonBase>();

		if (_tokenItemRemoveButton)
		{
			_removeButtonClickToken = _tokenItemRemoveButton.get().Click({ get_weak(), &TokenItem::TokenItemRemoveButton_Click });
		}

		IconChanged();
		ContentChanged();
		IsRemoveableChanged();
	}

	void TokenItem::TokenItemRemoveButton_Click([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		if (IsRemoveable())
		{
			Removing.invoke(*this, winrt::make<TokenItemRemovingEventArgs>(Content(), *this));
		}
	}

	void TokenItem::OnContentChanged(winrt::IInspectable const& oldContent, winrt::IInspectable const& newContent)
	{
		base_type::OnContentChanged(oldContent, newContent);
		ContentChanged();
	}

	void TokenItem::ContentChanged()
	{
		if (Content())
		{
			winrt::VisualStateManager::GoToState(*this, IconLeftState, true);
		}
		else
		{
			winrt::VisualStateManager::GoToState(*this, IconOnlyState, true);
		}
	}

	void TokenItem::OnIconPropertyChanged([[maybe_unused]] winrt::IconElement const& oldValue, [[maybe_unused]] winrt::IconElement const& newValue)
	{
		IconChanged();
	}

	void TokenItem::IconChanged()
	{
		if (Icon())
		{
			winrt::VisualStateManager::GoToState(*this, IconLeftState, true);
		}
		else
		{
			winrt::VisualStateManager::GoToState(*this, ContentOnlyState, true);
		}
	}

	void TokenItem::OnIsRemoveablePropertyChanged([[maybe_unused]] bool oldValue, [[maybe_unused]] bool newValue)
	{
		IsRemoveableChanged();
	}

	void TokenItem::IsRemoveableChanged()
	{
		if (IsRemoveable())
		{
			winrt::VisualStateManager::GoToState(*this, RemoveButtonVisibleState, true);
		}
		else
		{
			winrt::VisualStateManager::GoToState(*this, RemoveButtonNotVisibleState, true);
		}
	}
}
