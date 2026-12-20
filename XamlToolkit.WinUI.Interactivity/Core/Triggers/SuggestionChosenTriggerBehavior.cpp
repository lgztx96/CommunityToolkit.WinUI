#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "SuggestionChosenTriggerBehavior.h"
#if __has_include("SuggestionChosenTriggerBehavior.g.cpp")
#include "SuggestionChosenTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	SuggestionChosenTriggerBehavior::SuggestionChosenTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	SuggestionChosenTriggerBehavior::~SuggestionChosenTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty SuggestionChosenTriggerBehavior::UseSelectedItemProperty{ nullptr };

	bool SuggestionChosenTriggerBehavior::UseSelectedItem() const
	{
		return winrt::unbox_value_or<bool>(GetValue(UseSelectedItemProperty()), false);
	}

	void SuggestionChosenTriggerBehavior::UseSelectedItem(bool value)
	{
		SetValue(UseSelectedItemProperty(), winrt::box_value(value));
	}

	void SuggestionChosenTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source)
	{
		_eventToken = source.SuggestionChosen({ this, &SuggestionChosenTriggerBehavior::OnSuggestionChosen });
	}

	void SuggestionChosenTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source)
	{
		source.SuggestionChosen(_eventToken);
		_eventToken = {};
	}

	void SuggestionChosenTriggerBehavior::OnSuggestionChosen(
		winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& sender,
		winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBoxSuggestionChosenEventArgs const& args)
	{
		if (UseSelectedItem())
		{
			OnEvent(sender, args.SelectedItem());
		}
		else
		{
			OnEvent(sender, args);
		}
	}
}
