#include "pch.h"
#include "winrt_module_imports.h"
#include "../RichSuggestBox/RichSuggestBox.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void RichSuggestBox::EnsureProperties()
	{
		if (!PlaceholderTextProperty)
		{
			PlaceholderTextProperty = winrt::DependencyProperty::Register(
				L"PlaceholderText",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L"") });
		}
		if (!RichEditBoxStyleProperty)
		{
			RichEditBoxStyleProperty = winrt::DependencyProperty::Register(
				L"RichEditBoxStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
				L"Header",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &RichSuggestBox::OnHeaderChanged });
		}
		if (!HeaderTemplateProperty)
		{
			HeaderTemplateProperty = winrt::DependencyProperty::Register(
				L"HeaderTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!DescriptionProperty)
		{
			DescriptionProperty = winrt::DependencyProperty::Register(
				L"Description",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &RichSuggestBox::OnDescriptionChanged });
		}
		if (!PopupPlacementProperty)
		{
			PopupPlacementProperty = winrt::DependencyProperty::Register(
				L"PopupPlacement",
				winrt::xaml_typename<SuggestionPopupPlacementMode>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(SuggestionPopupPlacementMode::Floating), &RichSuggestBox::OnSuggestionPopupPlacementChanged });
		}
		if (!PopupCornerRadiusProperty)
		{
			PopupCornerRadiusProperty = winrt::DependencyProperty::Register(
				L"PopupCornerRadius",
				winrt::xaml_typename<winrt::CornerRadius>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Microsoft::UI::Xaml::CornerRadius{ 0, 0, 0, 0 }) });
		}
		if (!PopupHeaderProperty)
		{
			PopupHeaderProperty = winrt::DependencyProperty::Register(
				L"PopupHeader",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!PopupHeaderTemplateProperty)
		{
			PopupHeaderTemplateProperty = winrt::DependencyProperty::Register(
				L"PopupHeaderTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!PopupFooterProperty)
		{
			PopupFooterProperty = winrt::DependencyProperty::Register(
				L"PopupFooter",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!PopupFooterTemplateProperty)
		{
			PopupFooterTemplateProperty = winrt::DependencyProperty::Register(
				L"PopupFooterTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TokenBackgroundProperty)
		{
			TokenBackgroundProperty = winrt::DependencyProperty::Register(
				L"TokenBackground",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!TokenForegroundProperty)
		{
			TokenForegroundProperty = winrt::DependencyProperty::Register(
				L"TokenForeground",
				winrt::xaml_typename<winrt::SolidColorBrush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!PrefixesProperty)
		{
			PrefixesProperty = winrt::DependencyProperty::Register(
				L"Prefixes",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L""), &RichSuggestBox::OnPrefixesChanged });
		}
		if (!ClipboardPasteFormatProperty)
		{
			ClipboardPasteFormatProperty = winrt::DependencyProperty::Register(
				L"ClipboardPasteFormat",
				winrt::xaml_typename<winrt::RichEditClipboardFormat>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(RichEditClipboardFormat::AllFormats) });
		}
		if (!ClipboardCopyFormatProperty)
		{
			ClipboardCopyFormatProperty = winrt::DependencyProperty::Register(
				L"ClipboardCopyFormat",
				winrt::xaml_typename<winrt::RichEditClipboardFormat>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(RichEditClipboardFormat::AllFormats) });
		}
		if (!DisabledFormattingAcceleratorsProperty)
		{
			DisabledFormattingAcceleratorsProperty = winrt::DependencyProperty::Register(
				L"DisabledFormattingAccelerators",
				winrt::xaml_typename<winrt::DisabledFormattingAccelerators>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DisabledFormattingAccelerators::None) });
		}
	}
}
