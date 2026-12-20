#pragma once

#include "ItemClickTriggerBehavior.g.h"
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
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.ListViewBase.ItemClick"/> event of the <see cref="Microsoft.UI.Xaml.Controls.ListView"/> or <see cref="Microsoft.UI.Xaml.Controls.GridView"/>
	/// it is attached to is raised. The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ItemClickEventArgs"/> of the event, or just its
	/// <see cref="Microsoft.UI.Xaml.Controls.ItemClickEventArgs.ClickedItem"/> if <see cref="UseClickedItem"/> is set.
	/// </summary>
	/// <remarks>
	/// <para>
	/// The event is only raised if <see cref="Microsoft.UI.Xaml.Controls.ListViewBase.IsItemClickEnabled"/> is true, which the trigger does not change.
	/// </para>
	/// <para>
	/// The sender passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ListViewBase"/> that raised the event. Set <see cref="UseClickedItem"/> to pass the clicked
	/// item to an <see cref="InvokeCommandAction"/> without a converter. An <see cref="InvokeCommandAction.InputConverter"/> receives whatever
	/// parameter the trigger passes.
	/// </para>
	/// </remarks>
	struct ItemClickTriggerBehavior
		: ItemClickTriggerBehaviorT<ItemClickTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::ListViewBase>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ItemClickTriggerBehavior"/> class.
		/// </summary>
		ItemClickTriggerBehavior();

		~ItemClickTriggerBehavior();

		static void EnsureProperties();

		/// <summary>
		/// Identifies the <seealso cref="UseClickedItem"/> dependency property.
		/// </summary>
		static GlobalDependencyProperty UseClickedItemProperty;

		/// <summary>
		/// Gets or sets whether the parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.ItemClickEventArgs.ClickedItem"/> instead of the
		/// <see cref="Microsoft.UI.Xaml.Controls.ItemClickEventArgs"/>. This is a dependency property, and it is false by default.
		/// </summary>
		bool UseClickedItem() const;
		void UseClickedItem(bool value);

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::ListViewBase const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::ListViewBase const& source) override;

	private:
		/// <summary>Executes the actions with the event arguments, or the clicked item, as the parameter.</summary>
		void OnItemClick(
			winrt::Windows::Foundation::IInspectable const& sender,
			winrt::Microsoft::UI::Xaml::Controls::ItemClickEventArgs const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ItemClickTriggerBehavior : ItemClickTriggerBehaviorT<ItemClickTriggerBehavior, implementation::ItemClickTriggerBehavior>
	{
		ItemClickTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
