#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/Shadows/Effects.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void Effects::EnsureProperties()
	{
		if (!ShadowProperty)
		{
			ShadowProperty = winrt::DependencyProperty::RegisterAttached(
				L"Shadow",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::AttachedShadowBase>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Effects>(),
				winrt::PropertyMetadata(nullptr, &Effects::OnShadowChanged));
		}
	}
}
