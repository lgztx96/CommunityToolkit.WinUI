#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/ColorSources/UrlColorSource.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void UrlColorSource::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<winrt::hstring>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ winrt::box_value(L""), &UrlColorSource::OnSourceChanged });
		}
	}
}
