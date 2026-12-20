#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Text/TextBoxExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void TextBoxExtensions::EnsureProperties()
	{
		if (!MaskProperty)
		{
			MaskProperty = winrt::DependencyProperty::RegisterAttached(
				L"Mask",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(L""), &TextBoxExtensions::InitTextBoxMask));
		}
		if (!MaskPlaceholderProperty)
		{
			MaskPlaceholderProperty = winrt::DependencyProperty::RegisterAttached(
				L"MaskPlaceholder",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(L"_"), &TextBoxExtensions::InitTextBoxMask));
		}
		if (!CustomMaskProperty)
		{
			CustomMaskProperty = winrt::DependencyProperty::RegisterAttached(
				L"CustomMask",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(L""), &TextBoxExtensions::InitTextBoxMask));
		}
		if (!MaskStateProperty)
		{
			MaskStateProperty = winrt::DependencyProperty::RegisterAttached(
				L"MaskState",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!RegexProperty)
		{
			RegexProperty = winrt::DependencyProperty::RegisterAttached(
				L"Regex",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(L""), &TextBoxExtensions::TextBoxRegexPropertyOnChange));
		}
		if (!IsValidProperty)
		{
			IsValidProperty = winrt::DependencyProperty::RegisterAttached(
				L"IsValid",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!ValidationModeProperty)
		{
			ValidationModeProperty = winrt::DependencyProperty::RegisterAttached(
				L"ValidationMode",
				winrt::xaml_typename<XamlToolkit::WinUI::ValidationMode>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::ValidationMode::Normal), &TextBoxExtensions::TextBoxRegexPropertyOnChange));
		}
		if (!ValidationTypeProperty)
		{
			ValidationTypeProperty = winrt::DependencyProperty::RegisterAttached(
				L"ValidationType",
				winrt::xaml_typename<XamlToolkit::WinUI::ValidationType>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::ValidationType::Custom), &TextBoxExtensions::TextBoxRegexPropertyOnChange));
		}
		if (!RegexStateProperty)
		{
			RegexStateProperty = winrt::DependencyProperty::RegisterAttached(
				L"RegexState",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!SurfaceDialOptionsProperty)
		{
			SurfaceDialOptionsProperty = winrt::DependencyProperty::RegisterAttached(
				L"SurfaceDialOptions",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::SurfaceDialOptions>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::TextBoxExtensions>(),
				winrt::PropertyMetadata(nullptr, &TextBoxExtensions::OnSurfaceDialOptionsPropertyChanged));
		}
	}
}
