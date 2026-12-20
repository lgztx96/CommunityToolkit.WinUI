#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include "ItemInvokedTriggerBehavior.h"
#if __has_include("ItemInvokedTriggerBehavior.g.cpp")
#include "ItemInvokedTriggerBehavior.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	ItemInvokedTriggerBehavior::ItemInvokedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ItemInvokedTriggerBehavior::~ItemInvokedTriggerBehavior()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	GlobalDependencyProperty ItemInvokedTriggerBehavior::UseInvokedItemProperty{ nullptr };

	bool ItemInvokedTriggerBehavior::UseInvokedItem() const
	{
		return winrt::unbox_value_or<bool>(GetValue(UseInvokedItemProperty()), false);
	}

	void ItemInvokedTriggerBehavior::UseInvokedItem(bool value)
	{
		SetValue(UseInvokedItemProperty(), winrt::box_value(value));
	}

	void ItemInvokedTriggerBehavior::RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::ItemsView const& source)
	{
		_eventToken = source.ItemInvoked({ this, &ItemInvokedTriggerBehavior::OnItemInvoked });
	}

	void ItemInvokedTriggerBehavior::UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::ItemsView const& source)
	{
		source.ItemInvoked(_eventToken);
		_eventToken = {};
	}

	void ItemInvokedTriggerBehavior::OnItemInvoked(
		winrt::Microsoft::UI::Xaml::Controls::ItemsView const& sender,
		winrt::Microsoft::UI::Xaml::Controls::ItemsViewItemInvokedEventArgs const& args)
	{
		if (UseInvokedItem())
		{
			OnEvent(sender, args.InvokedItem());
		}
		else
		{
			OnEvent(sender, args);
		}
	}
}
