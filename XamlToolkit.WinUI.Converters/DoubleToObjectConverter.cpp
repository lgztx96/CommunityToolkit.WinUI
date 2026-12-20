// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.
// See the LICENSE file in the project root for more information.

#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "DoubleToObjectConverter.h"
#if __has_include("DoubleToObjectConverter.g.cpp")
#include "DoubleToObjectConverter.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "ConverterTools.h"

namespace winrt::XamlToolkit::WinUI::Converters::implementation
{
	DoubleToObjectConverter::DoubleToObjectConverter()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	DoubleToObjectConverter::~DoubleToObjectConverter()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::IInspectable DoubleToObjectConverter::TrueValue() const
	{
		return GetValue(TrueValueProperty());
	}

	void DoubleToObjectConverter::TrueValue(winrt::IInspectable const& value)
	{
		SetValue(TrueValueProperty(), value);
	}

	winrt::IInspectable DoubleToObjectConverter::FalseValue() const
	{
		return GetValue(FalseValueProperty());
	}

	void DoubleToObjectConverter::FalseValue(winrt::IInspectable const& value)
	{
		SetValue(FalseValueProperty(), value);
	}

	winrt::IInspectable DoubleToObjectConverter::NullValue() const
	{
		return GetValue(NullValueProperty());
	}

	void DoubleToObjectConverter::NullValue(winrt::IInspectable const& value)
	{
		SetValue(NullValueProperty(), value);
	}

	double DoubleToObjectConverter::GreaterThan() const
	{
		return winrt::unbox_value<double>(GetValue(GreaterThanProperty()));
	}

	void DoubleToObjectConverter::GreaterThan(double value)
	{
		SetValue(GreaterThanProperty(), winrt::box_value(value));
	}

	double DoubleToObjectConverter::LessThan() const
	{
		return winrt::unbox_value<double>(GetValue(LessThanProperty()));
	}

	void DoubleToObjectConverter::LessThan(double value)
	{
		SetValue(LessThanProperty(), winrt::box_value(value));
	}

	GlobalDependencyProperty DoubleToObjectConverter::TrueValueProperty{ nullptr };

	GlobalDependencyProperty DoubleToObjectConverter::FalseValueProperty{ nullptr };

	GlobalDependencyProperty DoubleToObjectConverter::NullValueProperty{ nullptr };

	GlobalDependencyProperty DoubleToObjectConverter::GreaterThanProperty{ nullptr };

	GlobalDependencyProperty DoubleToObjectConverter::LessThanProperty{ nullptr };

	winrt::IInspectable DoubleToObjectConverter::Convert(winrt::IInspectable const& value, winrt::TypeName targetType, winrt::IInspectable const& parameter, [[maybe_unused]] winrt::hstring const& language) const
	{
		if (!value)
		{
			return NullValue();
		}

		double vd = 0.0; // DEFAULT?
		if (const auto doubleValue = value.try_as<double>())
		{
			vd = doubleValue.value();
		}
		else if (const auto converted = ConverterTools::TryConvertValue<double>(value))
		{
			vd = *converted;
		}

		auto greaterThan = GreaterThan();
		auto lessThan = LessThan();
		bool boolValue = false;

		if (!std::isnan(greaterThan) && !std::isnan(lessThan))
		{
			if (vd > greaterThan && vd < lessThan)
			{
				boolValue = true;
			}
		}
		else if (!std::isnan(greaterThan) && vd > greaterThan)
		{
			boolValue = true;
		}
		else if (!std::isnan(lessThan) && vd < lessThan)
		{
			boolValue = true;
		}

		// Negate if needed
		if (ConverterTools::TryParseBool(parameter))
		{
			boolValue = !boolValue;
		}

		return ConverterTools::TryConvertValue(boolValue ? TrueValue() : FalseValue(), targetType);
	}

	winrt::IInspectable DoubleToObjectConverter::ConvertBack([[maybe_unused]] winrt::IInspectable const& value, [[maybe_unused]] winrt::TypeName targetType, [[maybe_unused]] winrt::IInspectable const& parameter, [[maybe_unused]] winrt::hstring const& language) const
	{
		throw hresult_not_implemented();
	}
}