#include "pch.h"
#include "winrt_module_imports.h"
#include "../ConstrainedBox/ConstrainedBox.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ConstrainedBox::EnsureProperties()
	{
		if (!ScaleXProperty)
		{
			ScaleXProperty = winrt::DependencyProperty::Register(
				L"ScaleX",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), &ConstrainedBox::ConstraintPropertyChanged });
		}
		if (!ScaleYProperty)
		{
			ScaleYProperty = winrt::DependencyProperty::Register(
				L"ScaleY",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(1.0), &ConstrainedBox::ConstraintPropertyChanged });
		}
		if (!MultipleXProperty)
		{
			MultipleXProperty = winrt::DependencyProperty::Register(
				L"MultipleX",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &ConstrainedBox::ConstraintPropertyChanged });
		}
		if (!MultipleYProperty)
		{
			MultipleYProperty = winrt::DependencyProperty::Register(
				L"MultipleY",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &ConstrainedBox::ConstraintPropertyChanged });
		}
		if (!AspectRatioProperty)
		{
			AspectRatioProperty = winrt::DependencyProperty::Register(
				L"AspectRatio",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::AspectRatio>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &ConstrainedBox::ConstraintPropertyChanged });
		}
	}
}
