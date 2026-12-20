#pragma once

#include "ItemInvokedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.ItemsView.ItemInvoked"/> event of the <see cref="Microsoft.UI.Xaml.Controls.ItemsView"/> it is attached to is raised.
	/// The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ItemsViewItemInvokedEventArgs"/> of the event, or just its
	/// <see cref="Microsoft.UI.Xaml.Controls.ItemsViewItemInvokedEventArgs.InvokedItem"/> if <see cref="UseInvokedItem"/> is set.
	/// </summary>
	/// <remarks>
	/// <para>
	/// The event is only raised if <see cref="Microsoft.UI.Xaml.Controls.ItemsView.IsItemInvokedEnabled"/> is true, which is not the default and which the
	/// trigger does not change.
	/// </para>
	/// <para>
	/// The sender passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ItemsView"/> that raised the event. Set <see cref="UseInvokedItem"/> to pass the invoked
	/// item to an <see cref="InvokeCommandAction"/> without a converter. An <see cref="InvokeCommandAction.InputConverter"/> receives whatever
	/// parameter the trigger passes.
	/// </para>
	/// </remarks>
	struct ItemInvokedTriggerBehavior
		: ItemInvokedTriggerBehaviorT<ItemInvokedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::ItemsView>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ItemInvokedTriggerBehavior"/> class.
		/// </summary>
		ItemInvokedTriggerBehavior();

		~ItemInvokedTriggerBehavior();

		static void EnsureProperties();

		/// <summary>
		/// Identifies the <seealso cref="UseInvokedItem"/> dependency property.
		/// </summary>
		static GlobalDependencyProperty UseInvokedItemProperty;

		/// <summary>
		/// Gets or sets whether the parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ItemsViewItemInvokedEventArgs.InvokedItem"/> instead of the
		/// <see cref="Microsoft.UI.Xaml.Controls.ItemsViewItemInvokedEventArgs"/>. This is a dependency property, and it is false by default.
		/// </summary>
		bool UseInvokedItem() const;
		void UseInvokedItem(bool value);

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::ItemsView const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::ItemsView const& source) override;

	private:
		/// <summary>Executes the actions with the event arguments, or the invoked item, as the parameter.</summary>
		void OnItemInvoked(
			winrt::Microsoft::UI::Xaml::Controls::ItemsView const& sender,
			winrt::Microsoft::UI::Xaml::Controls::ItemsViewItemInvokedEventArgs const& args);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ItemInvokedTriggerBehavior : ItemInvokedTriggerBehaviorT<ItemInvokedTriggerBehavior, implementation::ItemInvokedTriggerBehavior>
	{
		ItemInvokedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
