#include "pch.h"
#include "winrt_module_imports.h"
#include "../SwitchPresenter/SwitchPresenter.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SwitchPresenter::EnsureProperties()
	{
		if (!CurrentCaseProperty)
		{
			CurrentCaseProperty = winrt::DependencyProperty::Register(
				L"CurrentCase",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::Case>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!SwitchCasesProperty)
		{
			SwitchCasesProperty = winrt::DependencyProperty::Register(
				L"SwitchCases",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::CaseCollection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &SwitchPresenter::OnSwitchCasesPropertyChanged));
		}
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &SwitchPresenter::OnValuePropertyChanged));
		}
	}
}
