#include "pch.h"
#include "winrt_module_imports.h"
#include "../Segmented/SegmentedMarginConverter.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SegmentedMarginConverter::EnsureProperties()
	{
		if (!LeftItemMarginProperty)
		{
			LeftItemMarginProperty = winrt::DependencyProperty::Register(
				L"LeftItemMargin",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!MiddleItemMarginProperty)
		{
			MiddleItemMarginProperty = winrt::DependencyProperty::Register(
				L"MiddleItemMargin",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!RightItemMarginProperty)
		{
			RightItemMarginProperty = winrt::DependencyProperty::Register(
				L"RightItemMargin",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
