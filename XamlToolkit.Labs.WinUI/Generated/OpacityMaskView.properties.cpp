#include "pch.h"
#include "winrt_module_imports.h"
#include "../OpacityMaskView/OpacityMaskView.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	void OpacityMaskView::EnsureProperties()
	{
		if (!OpacityMaskProperty)
		{
			OpacityMaskProperty = winrt::DependencyProperty::Register(
				L"OpacityMask",
				winrt::xaml_typename<winrt::UIElement>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(nullptr, &OpacityMaskView::OnOpacityMaskChanged));
		}
	}
}
