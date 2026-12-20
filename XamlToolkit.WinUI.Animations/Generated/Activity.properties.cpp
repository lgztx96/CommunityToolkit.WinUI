#include "pch.h"
#include "winrt_module_imports.h"
#include "../Xaml/Activities/Activity.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Activity::EnsureProperties()
	{
		if (!DelayProperty)
		{
			DelayProperty = winrt::DependencyProperty::Register(
				L"Delay",
				winrt::xaml_typename<winrt::IReference<winrt::TimeSpan>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr });
		}
	}
}
