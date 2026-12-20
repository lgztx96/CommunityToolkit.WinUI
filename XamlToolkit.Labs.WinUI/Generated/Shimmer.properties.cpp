#include "pch.h"
#include "winrt_module_imports.h"
#include "../Shimmer/Shimmer.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void Shimmer::EnsureProperties()
	{
		if (!DurationProperty)
		{
			DurationProperty = winrt::DependencyProperty::Register(
				L"Duration",
				winrt::xaml_typename<winrt::TimeSpan>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{
					winrt::box_value(winrt::TimeSpan{ std::chrono::milliseconds(1600) }),
					&Shimmer::PropertyChanged });
		}
		if (!IsActiveProperty)
		{
			IsActiveProperty = winrt::DependencyProperty::Register(
				L"IsActive",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(true), &Shimmer::PropertyChanged });
		}
	}
}
