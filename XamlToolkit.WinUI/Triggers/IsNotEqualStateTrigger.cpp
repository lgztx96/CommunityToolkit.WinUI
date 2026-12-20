#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "IsNotEqualStateTrigger.h"
#include "IsEqualStateTrigger.h"
#if __has_include("IsNotEqualStateTrigger.g.cpp")
#include "IsNotEqualStateTrigger.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::implementation
{
	IsNotEqualStateTrigger::IsNotEqualStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	IsNotEqualStateTrigger::~IsNotEqualStateTrigger()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty IsNotEqualStateTrigger::ValueProperty{ nullptr };

	GlobalDependencyProperty IsNotEqualStateTrigger::ToProperty{ nullptr };

	void IsNotEqualStateTrigger::UpdateTrigger()
	{
		SetActive(!IsEqualStateTrigger::AreValuesEqual(Value(), To(), true));
	}

	void IsNotEqualStateTrigger::OnValuePropertyChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		winrt::get_self<IsNotEqualStateTrigger>(d.as<class_type>())->UpdateTrigger();
	}
}
