#include "pch.h"
#include "winrt_module_imports.h"
#include "../ItemsReorderAnimation.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
	using namespace ::winrt::Microsoft::UI::Composition;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void ItemsReorderAnimation::EnsureProperties()
	{
		if (!DurationProperty)
		{
			DurationProperty = winrt::DependencyProperty::RegisterAttached(
				L"Duration",
				winrt::xaml_typename<winrt::TimeSpan>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::ItemsReorderAnimation>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!ReorderAnimationProperty)
		{
			ReorderAnimationProperty = winrt::DependencyProperty::RegisterAttached(
				L"ReorderAnimation",
				winrt::xaml_typename<winrt::ImplicitAnimationCollection>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::ItemsReorderAnimation>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
