#include "pch.h"
#include "winrt_module_imports.h"
#include "../SwitchPresenter/SwitchConverter.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SwitchConverter::EnsureProperties()
	{
		if (!SwitchCasesProperty)
		{
			SwitchCasesProperty = winrt::DependencyProperty::Register(
				L"SwitchCases",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::CaseCollection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
