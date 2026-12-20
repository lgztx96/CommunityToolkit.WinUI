#pragma once

#include "ActionCollection.g.h"
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Windows::Foundation::Collections;
}

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	/// <summary>
	/// Represents a collection of IActions.
	/// </summary>
	struct ActionCollection : ReferenceTracker<ActionCollection, ActionCollectionT>
	{
		/// <summary>
		/// Initializes a new instance of the <see cref="ActionCollection"/> class.
		/// </summary>
		ActionCollection();

		~ActionCollection();

	private:
		void OnVectorChanged(
			winrt::IObservableVector<winrt::DependencyObject> const& sender,
			winrt::IVectorChangedEventArgs const& eventArgs);

		static void VerifyType(winrt::DependencyObject const& item);
	};
}

namespace winrt::XamlToolkit::WinUI::Interactivity::factory_implementation
{
	struct ActionCollection : ActionCollectionT<ActionCollection, implementation::ActionCollection>
	{
	};
}
