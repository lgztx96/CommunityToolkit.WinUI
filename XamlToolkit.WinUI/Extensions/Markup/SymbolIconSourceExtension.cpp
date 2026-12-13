#include "pch.h"
#include "winrt_module_imports.h"
#include "SymbolIconSourceExtension.h"
#if __has_include("SymbolIconSourceExtension.g.cpp")
#include "SymbolIconSourceExtension.g.cpp"
#endif

namespace winrt::XamlToolkit::WinUI::implementation
{
	winrt::IInspectable SymbolIconSourceExtension::ProvideValue() const
	{
		const auto fontSize = FontSize();
		const auto foreground = Foreground();

		winrt::FontIconSource fontIcon;
		fontIcon.Glyph(winrt::hstring{ static_cast<wchar_t>(Symbol()) });
		fontIcon.FontFamily(TextIconExtension::SymbolThemeFontFamily());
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

	winrt::IInspectable SymbolIconSourceExtension::ProvideValue([[maybe_unused]] winrt::IXamlServiceProvider const& provider) const
	{
		return ProvideValue();
	}
}
