#include "pch.h"
#include "winrt_module_imports.h"
#include "../TransitionHelper/TransitionHelper.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void TransitionHelper::EnsureProperties()
	{
		if (!IdProperty)
		{
			IdProperty = winrt::DependencyProperty::RegisterAttached(
				L"Id",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!IsIndependentProperty)
		{
			IsIndependentProperty = winrt::DependencyProperty::RegisterAttached(
				L"IsIndependent",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(false) });
		}
		if (!IndependentTranslationProperty)
		{
			IndependentTranslationProperty = winrt::DependencyProperty::RegisterAttached(
				L"IndependentTranslation",
				winrt::xaml_typename<winrt::IReference<winrt::Point>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
		if (!CoordinatedTargetProperty)
		{
			CoordinatedTargetProperty = winrt::DependencyProperty::RegisterAttached(
				L"CoordinatedTarget",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
