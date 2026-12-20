#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/BackdropBlurBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void BackdropBlurBrush::EnsureProperties()
	{
		if (!AmountProperty)
		{
			AmountProperty = winrt::DependencyProperty::Register(
				L"Amount",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(0.0), &BackdropBlurBrush::OnAmountChanged });
		}
	}
}
