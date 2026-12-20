#include "pch.h"
#include "winrt_module_imports.h"
#include "../TransitionHelper/ReverseTransitionAction.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void ReverseTransitionAction::EnsureProperties()
	{
		if (!TransitionProperty)
		{
			TransitionProperty = winrt::DependencyProperty::Register(
				L"Transition",
				winrt::xaml_typename<winrt::XamlToolkit::Labs::WinUI::TransitionHelper>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
