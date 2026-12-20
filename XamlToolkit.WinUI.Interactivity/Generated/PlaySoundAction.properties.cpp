#include "pch.h"
#include "winrt_module_imports.h"
#include "../Media/PlaySoundAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void PlaySoundAction::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(L"")));
		}
		if (!VolumeProperty)
		{
			VolumeProperty = winrt::DependencyProperty::Register(
				L"Volume",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(0.5)));
		}
	}
}
