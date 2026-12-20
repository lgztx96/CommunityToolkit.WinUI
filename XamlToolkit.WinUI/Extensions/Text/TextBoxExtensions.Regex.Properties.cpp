#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TextBoxExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
#pragma region Regex - Dependency Properties Registration

	GlobalDependencyProperty TextBoxExtensions::RegexProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::IsValidProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::ValidationModeProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::ValidationTypeProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::RegexStateProperty{ nullptr };

#pragma endregion

#pragma region Regex - Getters and Setters

	winrt::hstring TextBoxExtensions::GetRegex(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::hstring>(obj.GetValue(RegexProperty()));
	}

	void TextBoxExtensions::SetRegex(winrt::TextBox const& obj, winrt::hstring const& value)
	{
		obj.SetValue(RegexProperty(), winrt::box_value(value));
	}

	bool TextBoxExtensions::GetIsValid(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<bool>(obj.GetValue(IsValidProperty()));
	}

	void TextBoxExtensions::SetIsValid(winrt::TextBox const& obj, bool value)
	{
		obj.SetValue(IsValidProperty(), winrt::box_value(value));
	}

	winrt::XamlToolkit::WinUI::ValidationMode TextBoxExtensions::GetValidationMode(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::XamlToolkit::WinUI::ValidationMode>(obj.GetValue(ValidationModeProperty()));
	}

	void TextBoxExtensions::SetValidationMode(winrt::TextBox const& obj, winrt::XamlToolkit::WinUI::ValidationMode const& value)
	{
		obj.SetValue(ValidationModeProperty(), winrt::box_value(value));
	}

	winrt::XamlToolkit::WinUI::ValidationType TextBoxExtensions::GetValidationType(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::XamlToolkit::WinUI::ValidationType>(obj.GetValue(ValidationTypeProperty()));
	}

	void TextBoxExtensions::SetValidationType(winrt::TextBox const& obj, winrt::XamlToolkit::WinUI::ValidationType const& value)
	{
		obj.SetValue(ValidationTypeProperty(), winrt::box_value(value));
	}

#pragma endregion
}
