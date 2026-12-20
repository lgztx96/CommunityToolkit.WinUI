#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "IsEqualStateTrigger.h"
#if __has_include("IsEqualStateTrigger.g.cpp")
#include "IsEqualStateTrigger.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

#include "../Extensions/Foundation/EqualsHelper.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	IsEqualStateTrigger::IsEqualStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	IsEqualStateTrigger::~IsEqualStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty IsEqualStateTrigger::ValueProperty{ nullptr };

	GlobalDependencyProperty IsEqualStateTrigger::ToProperty{ nullptr };

	void IsEqualStateTrigger::UpdateTrigger()
	{
		SetActive(AreValuesEqual(Value(), To(), true));
	}

	void IsEqualStateTrigger::OnValuePropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		winrt::get_self<IsEqualStateTrigger>(d.as<class_type>())->UpdateTrigger();
	}

	bool IsEqualStateTrigger::AreValuesEqual(winrt::IInspectable const& value1, winrt::IInspectable const& value2, bool convertType)
	{
		if (convertType)
		{
			return EqualsHelper::ConvertibleEquals(value1, value2);
		}

		return EqualsHelper::AreEqual(value1, value2);
	}
}
