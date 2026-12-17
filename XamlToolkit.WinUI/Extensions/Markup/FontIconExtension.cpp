#include "pch.h"
#include "winrt_module_imports.h"
#include "FontIconExtension.h"
#if __has_include("FontIconExtension.g.cpp")
#include "FontIconExtension.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	FontIconExtension::FontIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	FontIconExtension::~FontIconExtension()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::IInspectable FontIconExtension::ProvideValue() const
	{
		const auto glyph = Glyph();
		if (glyph.empty())
		{
			throw hresult_invalid_argument(
				L"Glyph property must be set on FontIconExtension before calling ProvideValue.");
		}

		const auto fontFamily = FontFamily();
		const auto fontSize = FontSize();
		const auto foreground = Foreground();

		winrt::FontIcon fontIcon;
		fontIcon.Glyph(glyph);
		fontIcon.FontFamily(fontFamily ? fontFamily : TextIconExtension::SymbolThemeFontFamily());
		fontIcon.FontWeight(FontWeight());
		fontIcon.FontStyle(FontStyle());
		fontIcon.IsTextScaleFactorEnabled(IsTextScaleFactorEnabled());
		fontIcon.MirroredWhenRightToLeft(MirroredWhenRightToLeft());

		if (fontSize > 0)
		{
			fontIcon.FontSize(fontSize);
		}

		if (foreground)
		{
			fontIcon.Foreground(foreground);
		}

		return fontIcon;
	}

	winrt::IInspectable FontIconExtension::ProvideValue([[maybe_unused]] winrt::IXamlServiceProvider const& provider) const
	{
		return ProvideValue();
	}
}
