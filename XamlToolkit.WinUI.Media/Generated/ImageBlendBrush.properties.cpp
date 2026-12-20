#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/ImageBlendBrush.h"

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml::Media::Imaging;
	using namespace ::winrt::Microsoft::Graphics::Canvas::Effects;
}

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void ImageBlendBrush::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<ImageSource>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &ImageBlendBrush::OnSourceChanged });
		}
		if (!StretchProperty)
		{
			StretchProperty = winrt::DependencyProperty::Register(
				L"Stretch",
				winrt::xaml_typename<winrt::Stretch>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(Stretch::None), &ImageBlendBrush::OnStretchChanged });
		}
		if (!ModeProperty)
		{
			ModeProperty = winrt::DependencyProperty::Register(
				L"Mode",
				winrt::xaml_typename<ImageBlendMode>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(ImageBlendMode::Multiply), &ImageBlendBrush::OnModeChanged });
		}
	}
}
