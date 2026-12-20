#include "pch.h"
#include "winrt_module_imports.h"
#include "../Sizers/SizerBase.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void SizerBase::EnsureProperties()
	{
		if (!CursorProperty)
		{
			CursorProperty = winrt::DependencyProperty::Register(
				L"Cursor",
				winrt::xaml_typename<CursorEnum>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &SizerBase::OnOrientationPropertyChanged));
		}
		if (!DragIncrementProperty)
		{
			DragIncrementProperty = winrt::DependencyProperty::Register(
				L"DragIncrement",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(1.0)));
		}
		if (!KeyboardIncrementProperty)
		{
			KeyboardIncrementProperty = winrt::DependencyProperty::Register(
				L"KeyboardIncrement",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(8.0)));
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::Orientation::Vertical), &SizerBase::OnOrientationPropertyChanged));
		}
		if (!IsThumbVisibleProperty)
		{
			IsThumbVisibleProperty = winrt::DependencyProperty::Register(
				L"IsThumbVisible",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(true), &SizerBase::OnIsThumbVisiblePropertyChanged));
		}
	}
}
