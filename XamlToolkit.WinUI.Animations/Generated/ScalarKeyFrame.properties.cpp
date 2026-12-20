#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/KeyFrames/ScalarKeyFrame.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void ScalarKeyFrame::EnsureProperties()
	{
		if (!ValueProperty)
		{
			ValueProperty = winrt::DependencyProperty::Register(
				L"Value",
				winrt::xaml_typename<winrt::IReference<double>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
