#include "pch.h"
#include "winrt_module_imports.h"
#include "../Shadows/AttachedCardShadow.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void AttachedCardShadow::EnsureProperties()
	{
		if (!CornerRadiusProperty)
		{
			CornerRadiusProperty = winrt::DependencyProperty::Register(
				L"CornerRadius",
				winrt::xaml_typename<double>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(4.0), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
		if (!InnerContentClipModeProperty)
		{
			InnerContentClipModeProperty = winrt::DependencyProperty::Register(
				L"InnerContentClipMode",
				winrt::xaml_typename<enum InnerContentClipMode>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(InnerContentClipMode::CompositionGeometricClip), &AttachedShadowBase::OnDependencyPropertyChanged));
		}
	}
}
