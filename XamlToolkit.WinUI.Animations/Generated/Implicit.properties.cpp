#include "pch.h"
#include "winrt_module_imports.h"
#include "../Implicit.h"

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	void Implicit::EnsureProperties()
	{
		if (!ShowAnimationsProperty)
		{
			ShowAnimationsProperty = winrt::DependencyProperty::RegisterAttached(
				L"ShowAnimations",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::ImplicitAnimationSet>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Implicit>(),
				winrt::PropertyMetadata(nullptr, &Implicit::OnShowAnimationsPropertyChanged));
		}
		if (!HideAnimationsProperty)
		{
			HideAnimationsProperty = winrt::DependencyProperty::RegisterAttached(
				L"HideAnimations",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::ImplicitAnimationSet>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Implicit>(),
				winrt::PropertyMetadata(nullptr, &Implicit::OnHideAnimationsPropertyChanged));
		}
		if (!AnimationsProperty)
		{
			AnimationsProperty = winrt::DependencyProperty::RegisterAttached(
				L"Animations",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::ImplicitAnimationSet>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Animations::Implicit>(),
				winrt::PropertyMetadata(nullptr, &Implicit::OnAnimationsPropertyChanged));
		}
	}
}
