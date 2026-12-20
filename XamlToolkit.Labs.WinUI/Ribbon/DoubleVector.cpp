#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <ranges>
#include <string>
#include <string_view>
#endif
#include "DoubleVector.h"
#if __has_include("DoubleVector.g.cpp")
#include "DoubleVector.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	DoubleVector::DoubleVector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	DoubleVector::DoubleVector(winrt::Windows::Foundation::Collections::IIterable<double> const& values)
	{
		for (double v : values)
		{
			_values.push_back(v);
		}

		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	DoubleVector::DoubleVector(std::vector<double>&& values) : _values(values)
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	DoubleVector::~DoubleVector()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::XamlToolkit::Labs::WinUI::DoubleVector DoubleVector::CreateFromString(winrt::hstring const& value)
	{
		std::vector<double> doubles;

		for (const auto part : value | std::views::split(','))
		{
			std::wstring_view token(part);

			const auto start = token.find_first_not_of(L" \t\r\n");
			if (start == std::wstring_view::npos)
			{
				continue;
			}

			token.remove_prefix(start);

			const auto end = token.find_last_not_of(L" \t\r\n");
			token.remove_suffix(token.size() - end - 1);

			doubles.push_back(std::stod(std::wstring{ token }));
		}

		return winrt::make<DoubleVector>(std::move(doubles));
	}
}
