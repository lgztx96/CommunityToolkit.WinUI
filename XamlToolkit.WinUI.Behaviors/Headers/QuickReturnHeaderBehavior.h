#pragma once

#include "QuickReturnHeaderBehavior.g.h"
#include <xtk/ReferenceTracker.h>
#include "HeaderBehaviorBase.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Windows::Foundation;
}

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	/// <summary>
	/// Performs an animation on a ListView or GridView Header to make it quick return using composition.
	/// </summary>
	struct QuickReturnHeaderBehavior : ReferenceTracker<QuickReturnHeaderBehavior, QuickReturnHeaderBehaviorT>, HeaderBehaviorBase<QuickReturnHeaderBehavior>
	{
		QuickReturnHeaderBehavior();

		~QuickReturnHeaderBehavior();

		/// <summary>
		/// Show the header
		/// </summary>
		void Show();

	protected:
		/// <summary>
		/// Uses Composition API to get the UIElement and sets an ExpressionAnimation.
		/// </summary>
		/// <returns>true if the assignment was successful; otherwise, false.</returns>
		bool AssignAnimation() override;

		/// <summary>
		/// Stops the animation.
		/// </summary>
		void StopAnimation() override;

		/// <summary>
		/// Remove the animation from the UIElement.
		/// </summary>
		void RemoveAnimation() override;

	private:
		void OnViewChanged(winrt::IInspectable const& sender, winrt::ScrollViewerViewChangedEventArgs const& e);
		double _headerPosition{ 0.0 };

		winrt::ScrollViewer::ViewChanged_revoker _viewChangedRevoker;
	};
}

namespace winrt::XamlToolkit::WinUI::Behaviors::factory_implementation
{
	struct QuickReturnHeaderBehavior : QuickReturnHeaderBehaviorT<QuickReturnHeaderBehavior, implementation::QuickReturnHeaderBehavior>
	{
	};
}
