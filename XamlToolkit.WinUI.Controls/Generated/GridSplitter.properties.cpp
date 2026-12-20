#include "pch.h"
#include "winrt_module_imports.h"
#include "../Sizers/GridSplitter/GridSplitter.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void GridSplitter::EnsureProperties()
	{
		::winrt::XamlToolkit::WinUI::Controls::implementation::SizerBase::EnsureProperties();
		if (!ResizeDirectionProperty)
		{
			ResizeDirectionProperty = winrt::DependencyProperty::Register(
				L"GridResizeDirection",
				winrt::xaml_typename<GridResizeDirection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(GridResizeDirection::Auto), &GridSplitter::OnResizeDirectionPropertyChanged));
		}
		if (!ResizeBehaviorProperty)
		{
			ResizeBehaviorProperty = winrt::DependencyProperty::Register(
				L"GridResizeBehavior",
				winrt::xaml_typename<GridResizeBehavior>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(GridResizeBehavior::BasedOnAlignment)));
		}
		if (!ParentLevelProperty)
		{
			ParentLevelProperty = winrt::DependencyProperty::Register(
				L"ParentLevel",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0)));
		}
	}
}
