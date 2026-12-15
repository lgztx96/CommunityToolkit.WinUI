#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <cwchar>
#include <ranges>
#endif
#include "StringExtensions.h"

using std::operator""sv;

namespace winrt::XamlToolkit::WinUI
{
	static constexpr std::wstring_view Unbracket(std::wstring_view text)
	{
		if (text.size() >= 2 && text[0] == '<' && text[text.size() - 1] == '>')
		{
			return text.substr(1, static_cast<std::size_t>(text.size()) - 2);
		}

		return text;
	}

	static float ToFloat(std::wstring_view text)
	{
		return std::wcstof(text.data(), nullptr); // NOLINT(bugprone-suspicious-stringview-data-usage)
	}

	winrt::float2 ToVector2(std::wstring_view text)
	{
		if (text.empty())
		{
			return float2::zero();
		}

		text = Unbracket(text);
		if (text.find(',') == std::wstring_view::npos)
		{
			return winrt::float2{ ToFloat(text) };
		}
		else
		{
			auto vec = std::views::split(text, L","sv) |
					   std::views::transform([](auto&& range)
			{ return std::wstring_view(range); }) |
					   std::ranges::to<std::vector>();

			if (vec.size() == 2)
			{
				return winrt::float2(ToFloat(vec[0]), ToFloat(vec[1]));
			}
		}

		throw winrt::hresult_invalid_argument(
			winrt::format(L"Cannot convert {} to Vector2. Use the format \"float, float\"", text));
	}

	winrt::float3 ToVector3(std::wstring_view text)
	{
		if (text.empty())
		{
			return winrt::float3::zero();
		}

		text = Unbracket(text);
		if (text.find(',') == std::wstring_view::npos)
		{
			return winrt::float3{ ToFloat(text) };
		}
		else
		{
			auto vec = std::views::split(text, L","sv) |
					   std::views::transform([](auto&& range)
			{ return std::wstring_view(range); }) |
					   std::ranges::to<std::vector>();

			if (vec.size() == 3)
			{
				return winrt::float3(ToFloat(vec[0]), ToFloat(vec[1]), ToFloat(vec[2]));
			}
			else if (vec.size() == 2)
			{
				return winrt::float3(ToVector2(text), 0.0f);
			}
		}

		throw winrt::hresult_invalid_argument(
			winrt::format(L"Cannot convert {} to Vector3. Use the format \"float, float\" or \"float, float, float\"", text));
	}

	winrt::hstring ToString(winrt::float2 const& value)
	{
		return winrt::format(L"<{}, {}>", value.x, value.y);
	}

	winrt::hstring ToString(winrt::float3 const& value)
	{
		return winrt::format(L"<{}, {}, {}>", value.x, value.y, value.z);
	}
}
