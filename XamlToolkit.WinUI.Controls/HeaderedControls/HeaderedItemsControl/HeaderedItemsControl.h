#pragma once

#include "HeaderedItemsControl.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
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
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct HeaderedItemsControl : ReferenceTracker<HeaderedItemsControl, HeaderedItemsControlT>
	{
		HeaderedItemsControl();

		~HeaderedItemsControl();

		static void EnsureProperties();

		static void OnFooterChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnHeaderChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static inline GlobalDependencyProperty HeaderProperty;

		winrt::IInspectable Header() const
		{
			return GetValue(HeaderProperty());
		}

		void Header(winrt::IInspectable const& value)
		{
			SetValue(HeaderProperty(), value);
		}

		static inline GlobalDependencyProperty HeaderTemplateProperty;

		winrt::DataTemplate HeaderTemplate() const
		{
			return GetValue(HeaderTemplateProperty()).try_as<winrt::DataTemplate>();
		}

		void HeaderTemplate(winrt::DataTemplate const& value)
		{
			SetValue(HeaderTemplateProperty(), value);
		}

		static inline GlobalDependencyProperty FooterProperty;

		winrt::IInspectable Footer() const
		{
			return GetValue(FooterProperty());
		}

		void Footer(winrt::IInspectable const& value)
		{
			SetValue(FooterProperty(), value);
		}

		static inline GlobalDependencyProperty FooterTemplateProperty;

		winrt::DataTemplate FooterTemplate() const
		{
			return GetValue(FooterTemplateProperty()).try_as<winrt::DataTemplate>();
		}

		void FooterTemplate(winrt::DataTemplate const& value)
		{
			SetValue(FooterTemplateProperty(), value);
		}

		virtual void OnFooterChanged(winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue);

		virtual void OnHeaderChanged(winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue);
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct HeaderedItemsControl : HeaderedItemsControlT<HeaderedItemsControl, implementation::HeaderedItemsControl>
	{
		HeaderedItemsControl()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
