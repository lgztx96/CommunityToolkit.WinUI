#include "pch.h"
#include "winrt_module_imports.h"
#include "../SettingsControls/Helpers/StyleExtensions.h"

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	void StyleExtensions::EnsureProperties()
	{
		if (!ResourcesProperty)
		{
			ResourcesProperty = winrt::DependencyProperty::RegisterAttached(
				L"Resources",
				winrt::xaml_typename<winrt::ResourceDictionary>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::Controls::StyleExtensions>(),
				winrt::PropertyMetadata(nullptr, &StyleExtensions::ResourcesChanged));
		}
	}
}
