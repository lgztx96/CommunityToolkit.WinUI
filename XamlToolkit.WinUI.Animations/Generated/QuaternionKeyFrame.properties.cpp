#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/KeyFrames/QuaternionKeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void QuaternionKeyFrame::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
