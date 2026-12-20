#pragma once

#include "ItemsReorderAnimation.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	/// <summary>
	/// Provides the ability to assign a reorder animation to a ListViewBase.
	/// </summary>
	struct ItemsReorderAnimation
	{
		static void EnsureProperties();

		/// <summary>
		/// Gets the duration of the reorder animation.
		/// </summary>
		static winrt::TimeSpan GetDuration(winrt::ListViewBase const& listView);

		/// <summary>
		/// Sets the duration of the reorder animation.
		/// </summary>
		static void SetDuration(winrt::ListViewBase const& listView, winrt::TimeSpan const& value);

		/// <summary>
		/// Identifies the DurationProperty dependency property.
		/// </summary>
		static GlobalDependencyProperty DurationProperty;

		/// <summary>
		/// Identifies the attached "ReorderAnimation" <see cref="DependencyProperty"/>.
		/// </summary>
		static GlobalDependencyProperty ReorderAnimationProperty;

	private:
		static void OnDurationChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);
		static void AssignReorderAnimation(winrt::ListViewBase const& listView, winrt::TimeSpan const& duration);
		static void OnContainerContentChanging(winrt::ListViewBase const& sender, winrt::ContainerContentChangingEventArgs const& args);
		static void OnChoosingItemContainer(winrt::ListViewBase const& sender, winrt::ChoosingItemContainerEventArgs const& args);
		static void PokeUIElementZIndex(winrt::UIElement const& element);
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct ItemsReorderAnimation : ItemsReorderAnimationT<ItemsReorderAnimation, implementation::ItemsReorderAnimation>
	{
		ItemsReorderAnimation()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
