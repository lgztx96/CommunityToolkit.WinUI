// Wrapper for the XAML-generated XamlTypeInfo.Impl.g.cpp.
#include "pch.h"
#include "winrt_module_imports.h"

#if defined(__MINGW32__)
namespace winrt::XamlToolkit::WinUI::Controls::implementation { struct IXamlUserType; }
__CRT_UUID_DECL(::winrt::XamlToolkit::WinUI::Controls::implementation::IXamlUserType,
	0x63A5FDC1, 0x874E, 0x4D22, 0x9B, 0xC7, 0xA0, 0xE3, 0x48, 0x8A, 0xD5, 0xB2)
#endif

#if __has_include("Generated Files\\XamlTypeInfo.Impl.g.cpp")
#include "Generated Files\\XamlTypeInfo.Impl.g.cpp"
#endif