#pragma once

#if defined(__INTELLISENSE__) || !defined(WINRT_IMPORT_MODULE)
#include <string_view>
#include <winrt/Windows.Foundation.h>
#else
import std;
import winrt_base;
import winrt.Windows.Foundation;
#endif

template<typename TValue>
struct TypedResourceKey
{
	constexpr TypedResourceKey(std::wstring_view key) : key(key) {};
	operator winrt::param::hstring() const noexcept { return key; }
	std::wstring_view Key() const noexcept { return key; }

private:
	std::wstring_view key;
};