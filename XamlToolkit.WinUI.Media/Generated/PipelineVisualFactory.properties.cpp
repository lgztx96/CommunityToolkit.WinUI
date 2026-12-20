#include "pch.h"
#include "winrt_module_imports.h"
#include "../Visuals/PipelineVisualFactory.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void PipelineVisualFactory::EnsureProperties()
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
