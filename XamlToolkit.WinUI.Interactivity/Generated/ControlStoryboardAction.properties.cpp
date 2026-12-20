#include "pch.h"
#include "winrt_module_imports.h"
#include "../Media/ControlStoryboardAction.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void ControlStoryboardAction::EnsureProperties()
	{
		if (!ControlStoryboardOptionProperty)
		{
			ControlStoryboardOptionProperty = winrt::DependencyProperty::Register(
				L"ControlStoryboardOption",
				winrt::xaml_typename<enum ControlStoryboardOption>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(ControlStoryboardOption::Play)));
		}
		if (!StoryboardProperty)
		{
			StoryboardProperty = winrt::DependencyProperty::Register(
				L"Storyboard",
				winrt::xaml_typename<winrt::Storyboard>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!IsPausedProperty)
		{
			IsPausedProperty = winrt::DependencyProperty::RegisterAttached(
				L"IsPaused",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<winrt::Storyboard>(),
				winrt::PropertyMetadata(winrt::box_value(false)));
		}
	}
}
