#pragma once

#include "MetadataControl.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct MetadataControl : ReferenceTracker<MetadataControl, MetadataControlT>
	{
		static constexpr std::wstring_view TextContainerPart = L"TextContainer";

		MetadataControl();

		~MetadataControl();

		void OnApplyTemplate();

		static GlobalDependencyProperty SeparatorProperty;

		static void EnsureProperties();

		static void ClearProperties();

		winrt::hstring Separator() const
		{
			return winrt::unbox_value<winrt::hstring>(GetValue(SeparatorProperty()));
		}

		void Separator(winrt::hstring const& value)
		{
			SetValue(SeparatorProperty(), winrt::box_value(value));
		}

		static GlobalDependencyProperty AccessibleSeparatorProperty;

		winrt::hstring AccessibleSeparator() const
		{
			return winrt::unbox_value<winrt::hstring>(GetValue(AccessibleSeparatorProperty()));
		}

		void AccessibleSeparator(winrt::hstring const& value)
		{
			SetValue(AccessibleSeparatorProperty(), winrt::box_value(value));
		}

		static GlobalDependencyProperty ItemsProperty;

		winrt::IVector<MetadataItem> Items()
		{
			return winrt::unbox_value<winrt::IVector<MetadataItem>>(GetValue(ItemsProperty()));
		}

		void Items(winrt::IVector<MetadataItem> const& value)
		{
			SetValue(ItemsProperty(), winrt::box_value(value));
		}

		static GlobalDependencyProperty TextBlockStyleProperty;

		winrt::Style TextBlockStyle() const
		{
			return winrt::unbox_value<winrt::Style>(GetValue(TextBlockStyleProperty()));
		}

		void TextBlockStyle(winrt::Style const& value)
		{
			SetValue(TextBlockStyleProperty(), winrt::box_value(value));
		}

	private:
		static void OnMetadataItemsChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void OnActualThemeChanged(winrt::FrameworkElement const& sender, winrt::IInspectable const& args);

		void Update();

		void NotifyLiveRegionChanged();

		tracker_ref<winrt::TextBlock> _textContainer{ this, winrt::TextBlock{} };

		winrt::event_token _vectorChangedToken;
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct MetadataControl : MetadataControlT<MetadataControl, implementation::MetadataControl>
	{
		MetadataControl()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
