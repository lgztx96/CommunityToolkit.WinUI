#include "pch.h"
#include "winrt_module_imports.h"
#include "../ImageCropper/ImageCropperThumb.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ImageCropperThumb::EnsureProperties()
	{
		if (!XProperty)
		{
			XProperty = winrt::DependencyProperty::Register(
				L"X",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &ImageCropperThumb::OnXChanged));
		}
		if (!YProperty)
		{
			YProperty = winrt::DependencyProperty::Register(
				L"Y",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.0), &ImageCropperThumb::OnYChanged));
		}
	}
}
