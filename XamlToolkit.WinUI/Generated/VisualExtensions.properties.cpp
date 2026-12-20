#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Media/VisualExtensions.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void VisualExtensions::EnsureProperties()
	{
		if (!AnchorPointProperty)
		{
			AnchorPointProperty = winrt::DependencyProperty::RegisterAttached(
				L"AnchorPoint",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnAnchorPointChanged });
		}
		if (!CenterPointProperty)
		{
			CenterPointProperty = winrt::DependencyProperty::RegisterAttached(
				L"CenterPoint",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnCenterPointChanged });
		}
		if (!OffsetProperty)
		{
			OffsetProperty = winrt::DependencyProperty::RegisterAttached(
				L"Offset",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnOffsetChanged });
		}
		if (!TranslationProperty)
		{
			TranslationProperty = winrt::DependencyProperty::RegisterAttached(
				L"Translation",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnTranslationChanged });
		}
		if (!OpacityProperty)
		{
			OpacityProperty = winrt::DependencyProperty::RegisterAttached(
				L"Opacity",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ winrt::box_value(std::numeric_limits<double>::quiet_NaN()), &VisualExtensions::OnOpacityChanged });
		}
		if (!RotationAngleProperty)
		{
			RotationAngleProperty = winrt::DependencyProperty::RegisterAttached(
				L"RotationAngle",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ winrt::box_value(std::numeric_limits<double>::quiet_NaN()), &VisualExtensions::OnRotationAngleChanged });
		}
		if (!RotationAngleInDegreesProperty)
		{
			RotationAngleInDegreesProperty = winrt::DependencyProperty::RegisterAttached(
				L"RotationAngleInDegrees",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ winrt::box_value(std::numeric_limits<double>::quiet_NaN()), &VisualExtensions::OnRotationAngleInDegreesChanged });
		}
		if (!RotationAxisProperty)
		{
			RotationAxisProperty = winrt::DependencyProperty::RegisterAttached(
				L"RotationAxis",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnRotationAxisChanged });
		}
		if (!ScaleProperty)
		{
			ScaleProperty = winrt::DependencyProperty::RegisterAttached(
				L"Scale",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnScaleChanged });
		}
		if (!SizeProperty)
		{
			SizeProperty = winrt::DependencyProperty::RegisterAttached(
				L"Size",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ nullptr, &VisualExtensions::OnSizeChanged });
		}
		if (!NormalizedCenterPointProperty)
		{
			NormalizedCenterPointProperty = winrt::DependencyProperty::RegisterAttached(
				L"NormalizedCenterPoint",
				winrt::xaml_typename<bool>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::VisualExtensions>(),
				winrt::PropertyMetadata{ winrt::box_value(false), &VisualExtensions::OnNormalizedCenterPointChanged });
		}
	}
}
