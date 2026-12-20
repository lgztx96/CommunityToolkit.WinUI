#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ItemClickTriggerBehavior.h"
#if __has_include("ItemClickTriggerBehavior.g.cpp")
#include "ItemClickTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ItemClickTriggerBehavior::ItemClickTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ItemClickTriggerBehavior::~ItemClickTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty ItemClickTriggerBehavior::UseClickedItemProperty{ nullptr };

	bool ItemClickTriggerBehavior::UseClickedItem() const
	{
		return winrt::unbox_value_or<bool>(GetValue(UseClickedItemProperty()), false);
	}

	void ItemClickTriggerBehavior::UseClickedItem(bool value)
	{
		SetValue(UseClickedItemProperty(), winrt::box_value(value));
	}

	void ItemClickTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::ListViewBase const& source)
	{
		_eventToken = source.ItemClick({ this, &ItemClickTriggerBehavior::OnItemClick });
	}

	void ItemClickTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::ListViewBase const& source)
	{
		source.ItemClick(_eventToken);
		_eventToken = {};
	}

	void ItemClickTriggerBehavior::OnItemClick(
		winrt::Windows::Foundation::IInspectable const& sender,
		winrt::Microsoft::UI::Xaml::Controls::ItemClickEventArgs const& e)
	{
		if (UseClickedItem())
		{
			OnEvent(sender, e.ClickedItem());
		}
		else
		{
			OnEvent(sender, e);
		}
	}
}
