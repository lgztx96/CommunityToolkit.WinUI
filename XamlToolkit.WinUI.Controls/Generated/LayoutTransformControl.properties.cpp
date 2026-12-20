#include "pch.h"
#include "winrt_module_imports.h"
#include "../LayoutTransformControl/LayoutTransformControl.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::XamlToolkit::WinUI;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void LayoutTransformControl::EnsureProperties()
	{
		if (!ChildProperty)
		{
			ChildProperty = winrt::DependencyProperty::Register(
				L"Child",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &LayoutTransformControl::ChildChanged));
		}
		if (!TransformProperty)
		{
			TransformProperty = winrt::DependencyProperty::Register(
				L"Transform",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &LayoutTransformControl::TransformChanged));
		}
	}
}
