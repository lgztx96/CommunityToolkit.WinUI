#pragma once

#include "QuerySubmittedTriggerBehavior.g.h"
#include <xtk/ComponentProperties.h>
#include "../EventTrigger.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// A trigger that executes its actions when the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox.QuerySubmitted"/> event of the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox"/> it is
	/// attached to is raised. The parameter passed to the actions is the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxQuerySubmittedEventArgs"/> of the event, which has
	/// the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxQuerySubmittedEventArgs.QueryText"/> and the <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBoxQuerySubmittedEventArgs.ChosenSuggestion"/>.
	/// </summary>
	/// <remarks>
	/// The event is raised when the user commits a query, either by pressing Enter or by clicking the query button or a suggestion. The chosen
	/// suggestion is null if the user submitted the text without choosing one. The sender passed to the actions is the
	/// <see cref="Microsoft.UI.Xaml.Controls.AutoSuggestBox"/> that raised the event.
	/// </remarks>
	struct QuerySubmittedTriggerBehavior
		: QuerySubmittedTriggerBehaviorT<QuerySubmittedTriggerBehavior, EventTrigger<winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox>>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="QuerySubmittedTriggerBehavior"/> class.
		/// </summary>
		QuerySubmittedTriggerBehavior();

		~QuerySubmittedTriggerBehavior();

	protected:
		/// <inheritdoc/>
		void RegisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source) override;

		/// <inheritdoc/>
		void UnregisterEvent(winrt::Microsoft::UI::Xaml::Controls::AutoSuggestBox const& source) override;
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct QuerySubmittedTriggerBehavior : QuerySubmittedTriggerBehaviorT<QuerySubmittedTriggerBehavior, implementation::QuerySubmittedTriggerBehavior>
	{
		QuerySubmittedTriggerBehavior()
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EnsureProperties();
		}
	};
}
