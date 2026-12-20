#include "pch.h"
#include "winrt_module_imports.h"
#include "../Extensions/ScrollViewer/ScrollViewerExtensions.h"

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	void ScrollViewerExtensions::EnsureProperties()
	{
		if (!HorizontalScrollBarMarginProperty)
		{
			HorizontalScrollBarMarginProperty = winrt::DependencyProperty::RegisterAttached(
				L"HorizontalScrollBarMargin",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ScrollViewerExtensions>(),
				winrt::PropertyMetadata(nullptr, &ScrollViewerExtensions::OnHorizontalScrollBarMarginPropertyChanged));
		}
		
		if (!VerticalScrollBarMarginProperty)
		{
			VerticalScrollBarMarginProperty = winrt::DependencyProperty::RegisterAttached(
				L"VerticalScrollBarMargin",
				winrt::xaml_typename<winrt::Thickness>(),
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ScrollViewerExtensions>(),
				winrt::PropertyMetadata(nullptr, &ScrollViewerExtensions::OnVerticalScrollBarMarginPropertyChanged));
		}
	}
}

