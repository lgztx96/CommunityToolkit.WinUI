#include "pch.h"
#include "winrt_module_imports.h"
#include "../Core/IncrementalUpdateBehavior.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void IncrementalUpdateBehavior::EnsureProperties()
	{
		if (!PhaseProperty)
		{
			PhaseProperty = winrt::DependencyProperty::Register(
				L"Phase",
				winrt::xaml_typename<int>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(1), &IncrementalUpdateBehavior::OnPhaseChanged));
		}
		if (!IncrementalUpdaterProperty)
		{
			IncrementalUpdaterProperty = winrt::DependencyProperty::RegisterAttached(
				L"IncrementalUpdater",
				winrt::xaml_typename<winrt::IInspectable>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &IncrementalUpdateBehavior::OnIncrementalUpdaterChanged));
		}
	}
}
