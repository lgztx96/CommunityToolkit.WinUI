#include "pch.h"
#include "winrt_module_imports.h"
#include "../Sizers/ContentSizer/ContentSizer.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ContentSizer::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Controls::implementation::SizerBase::EnsureProperties();
		if (!IsDragInvertedProperty)
		{
			IsDragInvertedProperty = winrt::DependencyProperty::Register(
				L"IsDragInverted",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
		if (!TargetControlProperty)
		{
			TargetControlProperty = winrt::DependencyProperty::Register(
				L"TargetControl",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
