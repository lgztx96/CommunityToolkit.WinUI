#pragma once

#include "Adorner.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct AdornerLayer;

	struct Adorner : ReferenceTracker<Adorner, AdornerT>
	{
		friend struct AdornerLayer;

		Adorner();

		~Adorner();

		winrt::UIElement AdornedElement() const noexcept;

		void AdornedElement(winrt::UIElement const& value);

		wil::single_threaded_rw_property<winrt::XamlToolkit::Labs::WinUI::AdornerLayer> AdornerLayer;

		virtual void OnApplyTemplate() {}

		virtual void OnAttached() {}

		virtual void OnDetaching() {}

		void UpdateLayout();

		void OnLayoutUpdated(winrt::IInspectable const& sender, winrt::IInspectable const& e);

		static winrt::fire_and_forget final_release(std::unique_ptr<Adorner> self);

	private:
		void OnAdornedElementChanged(winrt::UIElement const& oldvalue, winrt::UIElement const& newvalue);

		void OnSizeChanged(winrt::IInspectable const& sender, winrt::SizeChangedEventArgs const& e);

		void OnAdornedElementLoaded(winrt::IInspectable const& source, winrt::RoutedEventArgs const& eventArgs);

		void OnAdornedElementUnloaded(winrt::IInspectable const& source, winrt::RoutedEventArgs const& eventArgs);

		tracker_ref<winrt::UIElement> _adornedElement{ this };
		winrt::event_token _adornedElementSizeChangedToken;
		winrt::event_token _adornedElementLoadedToken;
		winrt::event_token _adornedElementUnloadedToken;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct Adorner : AdornerT<Adorner, implementation::Adorner>
	{
		Adorner()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
