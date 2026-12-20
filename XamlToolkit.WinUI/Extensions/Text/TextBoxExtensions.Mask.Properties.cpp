#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TextBoxExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
#pragma region Mask - Dependency Properties Registration

	GlobalDependencyProperty TextBoxExtensions::MaskProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::MaskPlaceholderProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::CustomMaskProperty{ nullptr };

	GlobalDependencyProperty TextBoxExtensions::MaskStateProperty{ nullptr };

#pragma endregion

#pragma region Mask - Getters and Setters

	winrt::hstring TextBoxExtensions::GetMask(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::hstring>(obj.GetValue(MaskProperty()));
	}

	void TextBoxExtensions::SetMask(winrt::TextBox const& obj, winrt::hstring const& value)
	{
		obj.SetValue(MaskProperty(), winrt::box_value(value));
	}

	winrt::hstring TextBoxExtensions::GetMaskPlaceholder(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::hstring>(obj.GetValue(MaskPlaceholderProperty()));
	}

	void TextBoxExtensions::SetMaskPlaceholder(winrt::TextBox const& obj, winrt::hstring const& value)
	{
		obj.SetValue(MaskPlaceholderProperty(), winrt::box_value(value));
	}

	winrt::hstring TextBoxExtensions::GetCustomMask(winrt::TextBox const& obj)
	{
		return winrt::unbox_value<winrt::hstring>(obj.GetValue(CustomMaskProperty()));
	}

	void TextBoxExtensions::SetCustomMask(winrt::TextBox const& obj, winrt::hstring const& value)
	{
		obj.SetValue(CustomMaskProperty(), winrt::box_value(value));
	}

#pragma endregion
}
