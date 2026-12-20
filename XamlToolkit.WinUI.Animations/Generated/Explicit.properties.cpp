#include "pch.h"
#include "winrt_module_imports.h"
#include "../Explicit.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Explicit::EnsureProperties()
	{
		if (!AnimationsProperty)
		{
			AnimationsProperty = winrt::DependencyProperty::RegisterAttached(
				L"Animations",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::AnimationDictionary>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Explicit>(),
				winrt::PropertyMetadata(nullptr, &Explicit::OnAnimationsPropertyChanged));
		}
	}
}
