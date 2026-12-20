#include "pch.h"
#include "winrt_module_imports.h"
#include "../ColorAnalyzer/ColorPaletteSampler/ColorPaletteSampler.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void ColorPaletteSampler::EnsureProperties()
	{
		if (!SourceProperty)
		{
			SourceProperty = winrt::DependencyProperty::Register(
				L"Source",
				winrt::xaml_typename<ColorSource>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata{ nullptr, &ColorPaletteSampler::OnSourceChanged });
		}
	}
}
