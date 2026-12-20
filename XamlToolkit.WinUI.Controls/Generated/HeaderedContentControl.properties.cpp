#include "pch.h"
#include "winrt_module_imports.h"
#include "../HeaderedControls/HeaderedContentControl/HeaderedContentControl.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void HeaderedContentControl::EnsureProperties()
	{
		if (!HeaderProperty)
		{
			HeaderProperty = winrt::DependencyProperty::Register(
				L"Header",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, static_cast<void(*)(winrt::DependencyObject const&, winrt::DependencyPropertyChangedEventArgs const&)>(static_cast<void(*)(winrt::Microsoft::UI::Xaml::DependencyObject const&, winrt::Microsoft::UI::Xaml::DependencyPropertyChangedEventArgs const&)>(HeaderedContentControl::OnHeaderChanged)) });
		}
		if (!HeaderTemplateProperty)
		{
			HeaderTemplateProperty = winrt::DependencyProperty::Register(
				L"HeaderTemplate",
				winrt::xaml_typename<winrt::DataTemplate>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(winrt::Orientation::Vertical), &HeaderedContentControl::OnOrientationChanged });
		}
	}
}
