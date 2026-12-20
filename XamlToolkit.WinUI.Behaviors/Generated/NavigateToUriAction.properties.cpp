#include "pch.h"
#include "winrt_module_imports.h"
#include "../Actions/NavigateToUriAction.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void NavigateToUriAction::EnsureProperties()
	{
		if (!NavigateUriProperty)
		{
			NavigateUriProperty = winrt::DependencyProperty::Register(
				L"NavigateUri",
				winrt::xaml_typename<winrt::Uri>(),
				winrt::xaml_typename<class_type>(),
				nullptr);
		}
	}
}
