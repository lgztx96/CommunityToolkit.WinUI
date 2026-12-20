#include "pch.h"
#include "winrt_module_imports.h"
#include "../Viewport/ViewportBehavior.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void ViewportBehavior::EnsureProperties()
	{
		if (!IsInViewportProperty)
		{
			IsInViewportProperty = winrt::DependencyProperty::Register(
				L"IsInViewport",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false), &ViewportBehavior::OnIsInViewportChanged));
		}
		if (!IsFullyInViewportProperty)
		{
			IsFullyInViewportProperty = winrt::DependencyProperty::Register(
				L"IsFullyInViewport",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false), &ViewportBehavior::OnIsFullyInViewportChanged));
		}
		if (!IsAlwaysOnProperty)
		{
			IsAlwaysOnProperty = winrt::DependencyProperty::Register(
				L"IsAlwaysOn",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
	}
}
