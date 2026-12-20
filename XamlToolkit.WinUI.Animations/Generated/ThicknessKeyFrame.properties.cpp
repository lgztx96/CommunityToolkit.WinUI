#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/KeyFrames/ThicknessKeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void ThicknessKeyFrame::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IReference<winrt::Thickness>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
