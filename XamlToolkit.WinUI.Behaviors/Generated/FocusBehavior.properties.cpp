#include "pch.h"
#include "winrt_module_imports.h"
#include "../Focus/FocusBehavior.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void FocusBehavior::EnsureProperties()
	{
		if (!TargetsProperty)
		{
			TargetsProperty = winrt::DependencyProperty::Register(
				L"Targets",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Behaviors::FocusTargetList>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &FocusBehavior::OnTargetsPropertyChanged));
		}
		if (!FocusEngagementTimeoutProperty)
		{
			FocusEngagementTimeoutProperty = winrt::DependencyProperty::Register(
				L"FocusEngagementTimeout",
				winrt::xaml_typename<winrt::TimeSpan>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::TimeSpan{ std::chrono::milliseconds(100) })));
		}
	}
}
