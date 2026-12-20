#if defined(TOOLKIT_STATIC_ACTIVATION)

#include "pch.h"
#include <string>
#include <string_view>
#include <unknwn.h>
#include <roapi.h>
#include <winstring.h>
#include <oleauto.h>
#if defined(USE_WINRT_MODULES)
import winrt_base;
#else
#include <winrt/base.h>
#endif

#ifndef TOOLKIT_STATIC_COMPONENT_LIB
#error TOOLKIT_STATIC_COMPONENT_LIB must be defined
#endif
#ifndef TOOLKIT_STATIC_COMPONENT_PREFIX
#error TOOLKIT_STATIC_COMPONENT_PREFIX must be defined
#endif
#ifndef TOOLKIT_STATIC_EXPORT_NAME
#error TOOLKIT_STATIC_EXPORT_NAME must be defined
#endif

#define TOOLKIT_STATIC_CAT_IMPL(a, b) a##b
#define TOOLKIT_STATIC_CAT(a, b) TOOLKIT_STATIC_CAT_IMPL(a, b)
#define TOOLKIT_STATIC_WIDEN_IMPL(x) L##x
#define TOOLKIT_STATIC_WIDEN(x) TOOLKIT_STATIC_WIDEN_IMPL(x)
#define TOOLKIT_STATIC_FACTORY_NAME TOOLKIT_STATIC_CAT(TOOLKIT_STATIC_COMPONENT_LIB, _get_activation_factory)
#define TOOLKIT_STATIC_EXPORT_FACTORY_NAME TOOLKIT_STATIC_CAT(TOOLKIT_STATIC_EXPORT_NAME, _get_activation_factory)

void* __stdcall TOOLKIT_STATIC_FACTORY_NAME(std::wstring_view const& name);
extern "C" void* __stdcall TOOLKIT_STATIC_EXPORT_FACTORY_NAME(wchar_t const* data, std::size_t size) noexcept
{
    return TOOLKIT_STATIC_FACTORY_NAME(std::wstring_view{ data, size });
}

#if defined(_MSC_VER)
namespace
{
    std::int32_t(__stdcall* g_previous_winrt_activation_handler)(void*, winrt::guid const&, void**) noexcept = nullptr;

    std::int32_t __stdcall toolkit_activation_handler(void* classId, winrt::guid const& iid, void** factory) noexcept
    {
        HSTRING const id{ static_cast<HSTRING>(classId) };
        UINT32 length = 0;
        wchar_t const* buffer = ::WindowsGetStringRawBuffer(id, &length);
        std::wstring_view const name{ buffer, length };

        if (name.starts_with(TOOLKIT_STATIC_WIDEN(TOOLKIT_STATIC_COMPONENT_PREFIX)))
        {
            if (void* rawFactory = TOOLKIT_STATIC_FACTORY_NAME(name))
            {
                auto unknown = static_cast<IUnknown*>(rawFactory);
                std::int32_t const hr = unknown->QueryInterface(static_cast<GUID const&>(iid), factory);
                unknown->Release();
                return hr;
            }
        }

        if (g_previous_winrt_activation_handler)
        {
            return g_previous_winrt_activation_handler(classId, iid, factory);
        }

        std::int32_t hr = ::RoGetActivationFactory(id, static_cast<GUID const&>(iid), factory);
        if (hr == CO_E_NOTINITIALIZED)
        {
            HMODULE combase = ::LoadLibraryW(L"combase.dll");
            if (combase)
            {
                auto incrementUsage = reinterpret_cast<std::int32_t(__stdcall*)(void**)>(
                    ::GetProcAddress(combase, "CoIncrementMTAUsage"));
                if (incrementUsage)
                {
                    void* cookie = nullptr;
                    incrementUsage(&cookie);
                    hr = ::RoGetActivationFactory(id, static_cast<GUID const&>(iid), factory);
                }
                ::FreeLibrary(combase);
            }
        }
        if (hr == 0)
        {
            return 0;
        }

        IErrorInfo* errorInfo = nullptr;
        ::GetErrorInfo(0, &errorInfo);

        std::wstring path{ name };
        std::size_t count = 0;
        while (std::wstring::npos != (count = path.rfind(L'.')))
        {
            path.resize(count);
            path += L".dll";
            HMODULE library = ::LoadLibraryW(path.c_str());
            path.resize(path.size() - 4);
            if (!library)
            {
                continue;
            }

            auto libraryCall = reinterpret_cast<std::int32_t(__stdcall*)(void*, void**)>(::GetProcAddress(library, "DllGetActivationFactory"));
            if (!libraryCall)
            {
                ::FreeLibrary(library);
                continue;
            }

            void* libraryFactory = nullptr;
            if (libraryCall(classId, &libraryFactory) != 0 || !libraryFactory)
            {
                ::FreeLibrary(library);
                continue;
            }

            auto unknown = static_cast<IUnknown*>(libraryFactory);
            std::int32_t const qiHr = unknown->QueryInterface(static_cast<GUID const&>(iid), factory);
            unknown->Release();
            if (qiHr == 0)
            {
                return 0;
            }

            ::FreeLibrary(library);
        }

        if (errorInfo)
        {
            ::SetErrorInfo(0, errorInfo);
            errorInfo->Release();
        }
        return hr;
    }

    int __cdecl toolkit_early_init_winappruntime() noexcept
    {
        g_previous_winrt_activation_handler = winrt_activation_handler;
        winrt_activation_handler = &toolkit_activation_handler;
        return 0;
    }
}

#if defined(__clang__)
#define TOOLKIT_STATIC_USED __attribute__((used))
#else
#define TOOLKIT_STATIC_USED
#endif

#pragma section(".CRT$XIU", long, read)
extern "C" __declspec(allocate(".CRT$XIU")) TOOLKIT_STATIC_USED int (__cdecl* const TOOLKIT_STATIC_CAT(TOOLKIT_STATIC_EXPORT_NAME, _early_init_ptr))() = toolkit_early_init_winappruntime;
#endif

#endif
