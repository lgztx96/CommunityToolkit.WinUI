#include "pch.h"
#include "winrt_module_imports.h"
#include "../Brushes/PipelineBrush.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void PipelineBrush::EnsureProperties()
	{
		if (!EffectsProperty)
		{
			EffectsProperty = winrt::DependencyProperty::Register(
				L"Effects",
				winrt::xaml_typename<winrt::IVector<IPipelineEffect>>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr));
		}
	}
}
