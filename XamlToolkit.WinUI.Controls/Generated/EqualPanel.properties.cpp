#include "pch.h"
#include "winrt_module_imports.h"
#include "../Segmented/EqualPanel.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void EqualPanel::EnsureProperties()
	{
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{
					winrt::box_value(winrt::Orientation::Horizontal),
					&EqualPanel::OnEqualPanelPropertyChanged });
		}
		if (!SpacingProperty)
		{
			SpacingProperty = winrt::DependencyProperty::Register(
				L"Spacing",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &EqualPanel::OnEqualPanelPropertyChanged));
		}
	}
}
