#pragma once

#include "SuggestionChosenTriggerBehavior.g.h"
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
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox.SuggestionChosen"/> event of the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox"/> it is
	/// attached to is raised. The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxSuggestionChosenEventArgs"/> of the event, or just its
	/// <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxSuggestionChosenEventArgs.SelectedItem"/> if <see cref="UseSelectedItem"/> is set.
	/// </summary>
	/// <remarks>
	/// <para>
	/// The event is raised when the user chooses a suggestion, and also for each suggestion that the user moves to with the keyboard, so that the
	/// text of the box can follow it. It is not raised when the text is changed or submitted. To act only on the suggestion the user commits, use
	/// a <see cref="QuerySubmittedTriggerBehavior"/> instead, and check the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxQuerySubmittedEventArgs.ChosenSuggestion"/> of its
	/// event arguments, which is null if the user submitted the text without choosing a suggestion.
	/// </para>
	/// <para>
	/// The sender passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox"/> that raised the event. Set <see cref="UseSelectedItem"/> to pass the
	/// suggestion to an <see cref="InvokeCommandAction"/> without a converter. An <see cref="InvokeCommandAction.InputConverter"/> receives whatever
	/// parameter the trigger passes.
	/// </para>
	/// </remarks>
	struct SuggestionChosenTriggerBehavior
		: SuggestionChosenTriggerBehaviorT<SuggestionChosenTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="SuggestionChosenTriggerBehavior"/> class.
		/// </summary>
		SuggestionChosenTriggerBehavior();

		~SuggestionChosenTriggerBehavior();

		static void EnsureProperties();

		/// <summary>
		/// Identifies the <seealso cref="UseSelectedItem"/> dependency property.
		/// </summary>
		static GlobalDependencyProperty UseSelectedItemProperty;

		/// <summary>
		/// Gets or sets whether the parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxSuggestionChosenEventArgs.SelectedItem"/> instead of the
		/// <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxSuggestionChosenEventArgs"/>. This is a dependency property, and it is false by default.
		/// </summary>
		bool UseSelectedItem() const;
		void UseSelectedItem(bool value);

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source) override;

	private:
		/// <summary>Executes the actions with the event arguments, or the selected item, as the parameter.</summary>
		void OnSuggestionChosen(
			winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& sender,
			winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBoxSuggestionChosenEventArgs const& args);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct SuggestionChosenTriggerBehavior : SuggestionChosenTriggerBehaviorT<SuggestionChosenTriggerBehavior, implementation::SuggestionChosenTriggerBehavior>
	{
		SuggestionChosenTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
