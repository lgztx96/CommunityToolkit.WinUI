#include "pch.h"
#include "winrt_module_imports.h"
#include "../Focus/FocusTarget.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void FocusTarget::EnsureProperties()
	{
		if (!ControlProperty)
		{
			ControlProperty = winrt::DependencyProperty::Register(
				L"Control",
				winrt::xaml_typename<winrt::Control>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &FocusTarget::OnControlChanged));
		}
	}
}
