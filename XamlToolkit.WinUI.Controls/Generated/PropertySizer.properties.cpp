#include "pch.h"
#include "winrt_module_imports.h"
#include "../Sizers/PropertySizer/PropertySizer.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void PropertySizer::EnsureProperties()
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
		if (!BindingProperty)
		{
			BindingProperty = winrt::DependencyProperty::Register(
				L"Binding",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!MinimumProperty)
		{
			MinimumProperty = winrt::DependencyProperty::Register(
				L"Minimum",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0)));
		}
		if (!MaximumProperty)
		{
			MaximumProperty = winrt::DependencyProperty::Register(
				L"Maximum",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0)));
		}
	}
}
