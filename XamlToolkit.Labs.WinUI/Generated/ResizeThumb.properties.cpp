#include "pch.h"
#include "winrt_module_imports.h"
#include "../Adorners/ResizeElement/Thumb/ResizeThumb.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void ResizeThumb::EnsureProperties()
	{
		if (!DirectionProperty)
		{
			DirectionProperty = winrt::DependencyProperty::Register(
				L"Direction",
				winrt::xaml_typename<ResizeDirection>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ResizeDirection::None), &ResizeThumb::OnDirectionPropertyChanged));
		}
		if (!PositionModeProperty)
		{
			PositionModeProperty = winrt::DependencyProperty::Register(
				L"PositionMode",
				winrt::xaml_typename<ResizePositionMode>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ResizePositionMode::Canvas)));
		}
		if (!CursorProperty)
		{
			CursorProperty = winrt::DependencyProperty::Register(
				L"Cursor",
				winrt::xaml_typename<CursorEnum>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ResizeThumb::OnCursorPropertyChanged));
		}
		if (!TargetControlProperty)
		{
			TargetControlProperty = winrt::DependencyProperty::Register(
				L"TargetControl",
				winrt::xaml_typename<winrt::FrameworkElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!DragIncrementProperty)
		{
			DragIncrementProperty = winrt::DependencyProperty::Register(
				L"DragIncrement",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(1.0)));
		}
	}
}
