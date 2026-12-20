#include "pch.h"
#include "winrt_module_imports.h"
#include "../CameraPreview/CameraPreview.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void CameraPreview::EnsureProperties()
	{
		if (!IsFrameSourceGroupButtonVisibleProperty)
		{
			IsFrameSourceGroupButtonVisibleProperty = winrt::DependencyProperty::Register(
				L"IsFrameSourceGroupButtonVisible",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(true), &CameraPreview::IsFrameSourceGroupButtonVisibleChanged });
		}
	}
}
