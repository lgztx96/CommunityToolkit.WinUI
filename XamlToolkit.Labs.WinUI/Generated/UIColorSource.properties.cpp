#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/ColorSources/UIColorSource.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void UIColorSource::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<UIElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &UIColorSource::OnSourceChanged });
		}
	}
}
