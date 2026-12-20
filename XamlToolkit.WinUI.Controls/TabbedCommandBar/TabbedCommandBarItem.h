#pragma once

#include "TabbedCommandBarItem.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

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

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct TabbedCommandBarItem : ReferenceTracker<TabbedCommandBarItem, TabbedCommandBarItemT>
	{
		static constexpr auto PrimaryItemsControlPartName = L"PrimaryItemsControl";
		static constexpr auto MoreButtonPartName = L"MoreButton";

		TabbedCommandBarItem();

		~TabbedCommandBarItem();

		static void EnsureProperties();

		void OnApplyTemplate();

		static inline GlobalDependencyProperty HeaderProperty;

		winrt::IInspectable Header() const
		{
			return GetValue(HeaderProperty());
		}

		void Header(winrt::IInspectable const& value)
		{
			SetValue(HeaderProperty(), value);
		}

		static inline GlobalDependencyProperty IsContextualProperty;

		bool IsContextual() const
		{
			return winrt::unbox_value<bool>(GetValue(IsContextualProperty()));
		}

		void IsContextual(bool const& value)
		{
			SetValue(IsContextualProperty(), winrt::box_value(value));
		}

		static inline GlobalDependencyProperty OverflowButtonAlignmentProperty;

		winrt::HorizontalAlignment OverflowButtonAlignment() const
		{
			return winrt::unbox_value<winrt::HorizontalAlignment>(GetValue(OverflowButtonAlignmentProperty()));
		}

		void OverflowButtonAlignment(winrt::HorizontalAlignment const& value)
		{
			SetValue(OverflowButtonAlignmentProperty(), winrt::box_value(value));
		}

		static inline GlobalDependencyProperty CommandAlignmentProperty;

		winrt::HorizontalAlignment CommandAlignment() const
		{
			return winrt::unbox_value<winrt::HorizontalAlignment>(GetValue(CommandAlignmentProperty()));
		}

		void CommandAlignment(winrt::HorizontalAlignment const& value)
		{
			SetValue(CommandAlignmentProperty(), winrt::box_value(value));
		}

	private:
		tracker_ref<winrt::ItemsControl> _primaryItemsControl{ this };
		tracker_ref<winrt::Button> _moreButton{ this };
		int64_t _commandAlignmentChangedToken{ 0 };
		int64_t _overflowAlignmentChangedToken{ 0 };
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct TabbedCommandBarItem : TabbedCommandBarItemT<TabbedCommandBarItem, implementation::TabbedCommandBarItem>
	{
		TabbedCommandBarItem()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
