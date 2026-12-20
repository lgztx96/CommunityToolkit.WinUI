#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/ColorSources/StreamColorSource.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void StreamColorSource::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<winrt::IRandomAccessStream>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &StreamColorSource::OnSourceChanged });
		}
	}
}
