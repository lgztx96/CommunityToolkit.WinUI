#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "TransitionHelper.h"

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	GlobalDependencyProperty TransitionHelper::IdProperty{ nullptr };

	GlobalDependencyProperty TransitionHelper::IsIndependentProperty{ nullptr };

	GlobalDependencyProperty TransitionHelper::IndependentTranslationProperty{ nullptr };

	GlobalDependencyProperty TransitionHelper::CoordinatedTargetProperty{ nullptr };

	winrt::hstring TransitionHelper::GetId(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value_or<winrt::hstring>(obj.GetValue(IdProperty()), L"");
	}

	void TransitionHelper::SetId(winrt::DependencyObject const& obj, winrt::hstring const& value)
	{
		obj.SetValue(IdProperty(), winrt::box_value(value));
	}

	bool TransitionHelper::GetIsIndependent(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value<bool>(obj.GetValue(IsIndependentProperty()));
	}

	void TransitionHelper::SetIsIndependent(winrt::DependencyObject const& obj, bool value)
	{
		obj.SetValue(IsIndependentProperty(), winrt::box_value(value));
	}

	winrt::IReference<winrt::Point> TransitionHelper::GetIndependentTranslation(winrt::DependencyObject const& obj)
	{
		return obj.GetValue(IndependentTranslationProperty()).try_as<winrt::IReference<winrt::Point>>();
	}

	void TransitionHelper::SetIndependentTranslation(winrt::DependencyObject const& obj, winrt::IReference<winrt::Point> const& value)
	{
		obj.SetValue(IndependentTranslationProperty(), value);
	}

	winrt::hstring TransitionHelper::GetCoordinatedTarget(winrt::DependencyObject const& obj)
	{
		return winrt::unbox_value_or<winrt::hstring>(obj.GetValue(CoordinatedTargetProperty()), L"");
	}

	void TransitionHelper::SetCoordinatedTarget(winrt::DependencyObject const& obj, winrt::hstring const& value)
	{
		obj.SetValue(CoordinatedTargetProperty(), winrt::box_value(value));
	}
}
