#include "pch.h"
#include "winrt_module_imports.h"
#include "../Trigger.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void Trigger::EnsureProperties()
	{
		if (!ActionsProperty)
		{
			ActionsProperty = winrt::DependencyProperty::Register(
				L"Actions",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Interactivity::ActionCollection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
