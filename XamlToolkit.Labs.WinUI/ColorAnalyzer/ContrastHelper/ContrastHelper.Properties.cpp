#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ContrastHelper.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	GlobalDependencyProperty ContrastHelper::OpponentProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::MinRatioProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::ContrastRatioProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::OriginalColorProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::OriginalContrastRatioProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::CallbackObjectProperty{ nullptr };

	GlobalDependencyProperty ContrastHelper::CallbackProperty{ nullptr };

	winrt::Color ContrastHelper::GetOpponent(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<winrt::Color>(obj.GetValue(OpponentProperty()));
	}

	void ContrastHelper::SetOpponent(winrt::DependencyObject const& obj, winrt::Color const& value)
	{
		obj.SetValue(OpponentProperty(), winrt::box_value(value));
	}

	double ContrastHelper::GetMinRatio(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<double>(obj.GetValue(MinRatioProperty()));
	}

	void ContrastHelper::SetMinRatio(winrt::DependencyObject const& obj, double value)
	{
		obj.SetValue(MinRatioProperty(), winrt::box_value(value));
	}

	double ContrastHelper::GetContrastRatio(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<double>(obj.GetValue(ContrastRatioProperty()));
	}

	void ContrastHelper::SetContrastRatio(winrt::DependencyObject const& obj, double value)
	{
		obj.SetValue(ContrastRatioProperty(), winrt::box_value(value));
	}

	winrt::Color ContrastHelper::GetOriginalColor(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<winrt::Color>(obj.GetValue(OriginalColorProperty()));
	}

	void ContrastHelper::SetOriginalColor(winrt::DependencyObject const& obj, winrt::Color const& value)
	{
		obj.SetValue(OriginalColorProperty(), winrt::box_value(value));
	}

	double ContrastHelper::GetOriginalContrastRatio(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<double>(obj.GetValue(OriginalContrastRatioProperty()));
	}

	void ContrastHelper::SetOriginalContrastRatio(winrt::DependencyObject const& obj, double value)
	{
		obj.SetValue(OriginalContrastRatioProperty(), winrt::box_value(value));
	}

	winrt::DependencyObject ContrastHelper::GetCallbackObject(winrt::DependencyObject const& obj)
	{
		return obj.GetValue(CallbackObjectProperty()).try_as<winrt::DependencyObject>();
	}

	void ContrastHelper::SetCallbackObject(winrt::DependencyObject const& obj, winrt::DependencyObject const& value)
	{
		obj.SetValue(CallbackObjectProperty(), value);
	}

	int64_t ContrastHelper::GetCallback(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<int64_t>(obj.GetValue(CallbackProperty()));
	}

	void ContrastHelper::SetCallback(winrt::DependencyObject const& obj, int64_t value)
	{
		obj.SetValue(CallbackProperty(), winrt::box_value(value));
	}
}
