#include "pch.h"
#include "winrt_module_imports.h"
#include "../TokenizingTextBox/TokenizingTextBox.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void TokenizingTextBox::EnsureProperties()
	{
		if (!AutoSuggestBoxStyleProperty)
		{
			AutoSuggestBoxStyleProperty = winrt::DependencyProperty::Register(
				L"AutoSuggestBoxStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!AutoSuggestBoxTextBoxStyleProperty)
		{
			AutoSuggestBoxTextBoxStyleProperty = winrt::DependencyProperty::Register(
				L"AutoSuggestBoxTextBoxStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TextMemberPathProperty)
		{
			TextMemberPathProperty = winrt::DependencyProperty::Register(
				L"TextMemberPath",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!TokenItemTemplateProperty)
		{
			TokenItemTemplateProperty = winrt::DependencyProperty::Register(
				L"TokenItemTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TokenItemTemplateSelectorProperty)
		{
			TokenItemTemplateSelectorProperty = winrt::DependencyProperty::Register(
				L"TokenItemTemplateSelector",
				winrt::xaml_typename<winrt::DataTemplateSelector>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TokenDelimiterProperty)
		{
			TokenDelimiterProperty = winrt::DependencyProperty::Register(
				L"TokenDelimiter",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L" ") });
		}
		if (!TokenSpacingProperty)
		{
			TokenSpacingProperty = winrt::DependencyProperty::Register(
				L"TokenSpacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!PlaceholderTextProperty)
		{
			PlaceholderTextProperty = winrt::DependencyProperty::Register(
				L"PlaceholderText",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L""), &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!QueryIconProperty)
		{
			QueryIconProperty = winrt::DependencyProperty::Register(
				L"QueryIcon",
				winrt::xaml_typename<winrt::IconSource>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!TextProperty)
		{
			TextProperty = winrt::DependencyProperty::Register(
				L"Text",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L""), &TokenizingTextBox::OnTextPropertyChanged });
		}
		if (!SuggestedItemsSourceProperty)
		{
			SuggestedItemsSourceProperty = winrt::DependencyProperty::Register(
				L"SuggestedItemsSource",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!SuggestedItemTemplateProperty)
		{
			SuggestedItemTemplateProperty = winrt::DependencyProperty::Register(
				L"SuggestedItemTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnAutoSuggestBoxAppearanceChanged });
		}
		if (!SuggestedItemTemplateSelectorProperty)
		{
			SuggestedItemTemplateSelectorProperty = winrt::DependencyProperty::Register(
				L"SuggestedItemTemplateSelector",
				winrt::xaml_typename<winrt::DataTemplateSelector>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!SuggestedItemContainerStyleProperty)
		{
			SuggestedItemContainerStyleProperty = winrt::DependencyProperty::Register(
				L"SuggestedItemContainerStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TabNavigateBackOnArrowProperty)
		{
			TabNavigateBackOnArrowProperty = winrt::DependencyProperty::Register(
				L"TabNavigateBackOnArrow",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false) });
		}
		if (!MaximumTokensProperty)
		{
			MaximumTokensProperty = winrt::DependencyProperty::Register(
				L"MaximumTokens",
				winrt::xaml_typename<int32_t>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &TokenizingTextBox::OnMaximumTokensChanged });
		}
	}
}
