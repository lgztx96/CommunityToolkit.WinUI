#include "pch.h"
#include "winrt_module_imports.h"
#include "BitmapIconExtension.h"
#if __has_include("BitmapIconExtension.g.cpp")
#include "BitmapIconExtension.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	BitmapIconExtension::BitmapIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	BitmapIconExtension::~BitmapIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::IInspectable BitmapIconExtension::ProvideValue() const
	{
		winrt::BitmapIcon icon;
		icon.ShowAsMonochrome(ShowAsMonochrome());
		icon.UriSource(Source());
		return icon;
	}

	winrt::IInspectable BitmapIconExtension::ProvideValue(
		[[maybe_unused]] winrt::IXamlServiceProvider const& provider) const
	{
		return ProvideValue();
	}
}
