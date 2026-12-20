#include "pch.h"
#include "winrt_module_imports.h"
#include "../RangeSelector/RangeSelector.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void RangeSelector::EnsureProperties()
	{
		if (!MinimumProperty)
		{
			MinimumProperty = winrt::DependencyProperty::Register(
				L"Minimum",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DefaultMinimum), &RangeSelector::MinimumChangedCallback });
		}
		if (!MaximumProperty)
		{
			MaximumProperty = winrt::DependencyProperty::Register(
				L"Maximum",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DefaultMaximum), &RangeSelector::MaximumChangedCallback });
		}
		if (!RangeStartProperty)
		{
			RangeStartProperty = winrt::DependencyProperty::Register(
				L"RangeStart",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DefaultMinimum), &RangeSelector::RangeMinChangedCallback });
		}
		if (!RangeEndProperty)
		{
			RangeEndProperty = winrt::DependencyProperty::Register(
				L"RangeEnd",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DefaultMaximum), &RangeSelector::RangeMaxChangedCallback });
		}
		if (!StepFrequencyProperty)
		{
			StepFrequencyProperty = winrt::DependencyProperty::Register(
				L"StepFrequency",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(DefaultStepFrequency) });
		}
		if (!OrientationProperty)
		{
			OrientationProperty = winrt::DependencyProperty::Register(
				L"Orientation",
				winrt::xaml_typename<winrt::Orientation>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{
					winrt::box_value(winrt::Orientation::Horizontal),
					&RangeSelector::OrientationChangedCallback });
		}
	}
}
