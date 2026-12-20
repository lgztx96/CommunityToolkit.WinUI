#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ChangeDependencyPropertyAction.h"
#if __has_include("ChangeDependencyPropertyAction.g.cpp")
#include "ChangeDependencyPropertyAction.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	GlobalDependencyProperty ChangeDependencyPropertyAction::TargetObjectProperty{ nullptr };

	GlobalDependencyProperty ChangeDependencyPropertyAction::ValueProperty{ nullptr };

	ChangeDependencyPropertyAction::ChangeDependencyPropertyAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ChangeDependencyPropertyAction::~ChangeDependencyPropertyAction()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::IInspectable ChangeDependencyPropertyAction::Value() const
	{
		return GetValue(ValueProperty());
	}

	void ChangeDependencyPropertyAction::Value(winrt::IInspectable const& value)
	{
		SetValue(ValueProperty(), value);
	}

	winrt::DependencyObject ChangeDependencyPropertyAction::TargetObject() const
	{
		return GetValue(TargetObjectProperty()).try_as<winrt::DependencyObject>();
	}

	void ChangeDependencyPropertyAction::TargetObject(winrt::DependencyObject const& value)
	{
		SetValue(TargetObjectProperty(), value);
	}

	winrt::IInspectable ChangeDependencyPropertyAction::Execute(winrt::IInspectable const& sender, [[maybe_unused]] winrt::IInspectable const& parameter)
	{
		winrt::DependencyObject targetObject{ nullptr };
		if (ReadLocalValue(ChangeDependencyPropertyAction::TargetObjectProperty()) != winrt::DependencyProperty::UnsetValue())
		{
			targetObject = TargetObject();
		}
		else
		{
			targetObject = sender.try_as<winrt::DependencyObject>();
		}

		const auto poperty = Property();
		if (!targetObject || !poperty)
		{
			return winrt::box_value(false);
		}

		targetObject.SetValue(poperty, Value());
		return winrt::box_value(true);
	}
}
