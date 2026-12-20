#include "pch.h"
#include "winrt_module_imports.h"
#include "../ImageCropper/ImageCropper.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void ImageCropper::EnsureProperties()
	{
		if (!AspectRatioProperty)
		{
			AspectRatioProperty = winrt::DependencyProperty::Register(
				L"AspectRatio",
				winrt::xaml_typename<winrt::IReference<double>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ImageCropper::OnAspectRatioChanged));
		}
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<winrt::Uri>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &ImageCropper::OnSourceChanged));
		}
		if (!CropShapeProperty)
		{
			CropShapeProperty = winrt::DependencyProperty::Register(
				L"CropShape",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::CropShape>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(CropShape::
															 Rectangular),
										OnCropShapeChanged));
		}
		if (!MaskProperty)
		{
			MaskProperty = winrt::DependencyProperty::Register(
				L"Mask",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!OverlayProperty)
		{
			OverlayProperty = winrt::DependencyProperty::Register(
				L"Overlay",
				winrt::xaml_typename<winrt::Brush>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!PrimaryThumbStyleProperty)
		{
			PrimaryThumbStyleProperty = winrt::DependencyProperty::Register(
				L"PrimaryThumbStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!SecondaryThumbStyleProperty)
		{
			SecondaryThumbStyleProperty = winrt::DependencyProperty::Register(
				L"SecondaryThumbStyle",
				winrt::xaml_typename<winrt::Style>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ThumbPlacementProperty)
		{
			ThumbPlacementProperty = winrt::DependencyProperty::Register(
				L"ThumbPlacement",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::ThumbPlacement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ThumbPlacement::All), &ImageCropper::OnThumbPlacementChanged));
		}
	}
}
