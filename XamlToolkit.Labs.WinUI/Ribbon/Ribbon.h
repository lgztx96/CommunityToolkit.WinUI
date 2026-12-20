#pragma once

#include "Ribbon.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct Ribbon : ReferenceTracker<Ribbon, RibbonT>
	{
		static constexpr std::wstring_view PanelTemplatePart = L"Panel";
		static constexpr std::wstring_view ScrollViewerTemplatePart = L"ScrollViewer";
		static constexpr std::wstring_view ScrollDecrementButtonTempatePart = L"ScrollDecrementButton";
		static constexpr std::wstring_view ScrollIncrementButtonTempatePart = L"ScrollIncrementButton";
		static constexpr std::wstring_view ScrollButtonGroupNameTemplatePart = L"ScrollButtonGroup";
		static constexpr std::wstring_view NoButtonsStateTemplatePart = L"NoButtons";
		static constexpr std::wstring_view DecrementButtonStateTemplatePart = L"DecrementButton";
		static constexpr std::wstring_view IncrementButtonStateTemplatePart = L"IncrementButton";
		static constexpr std::wstring_view BothButtonsStateTemplatePart = L"BothButtons";
		static constexpr std::wstring_view OptionsGroupNameTemplatePart = L"OptionsGroup";
		static constexpr std::wstring_view OptionsVisibleStateTemplatePart = L"OptionsVisible";
		static constexpr std::wstring_view OptionsCollapsedStateTemplatePart = L"OptionsCollapsed";

		Ribbon();

		~Ribbon();

		void OnApplyTemplate();

		static void EnsureProperties();

		winrt::IVector<winrt::UIElement> Items() const noexcept { return _items; }

		static GlobalDependencyProperty ScrollStepProperty;

		double ScrollStep() const { return winrt::unbox_value<double>(GetValue(ScrollStepProperty())); }

		void ScrollStep(double value) { SetValue(ScrollStepProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty OptionsFlyoutProperty;

		winrt::FlyoutBase OptionsFlyout() const { return GetValue(OptionsFlyoutProperty()).try_as<winrt::FlyoutBase>(); }

		void OptionsFlyout(winrt::FlyoutBase const& value) { SetValue(OptionsFlyoutProperty(), value); }

		static GlobalDependencyProperty OptionsAccessibleNameProperty;

		winrt::hstring OptionsAccessibleName() const { return winrt::unbox_value<winrt::hstring>(GetValue(OptionsAccessibleNameProperty())); }

		void OptionsAccessibleName(winrt::hstring const& value) { SetValue(OptionsAccessibleNameProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty OptionsAccessKeyProperty;

		winrt::hstring OptionsAccessKey() const { return winrt::unbox_value<winrt::hstring>(GetValue(OptionsAccessKeyProperty())); }

		void OptionsAccessKey(winrt::hstring const& value) { SetValue(OptionsAccessKeyProperty(), winrt::box_value(value)); }

	private:
		static void OnOptionsFlyoutPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void OnItemsVectorChanged(winrt::IObservableVector<winrt::UIElement> const& sender, winrt::IVectorChangedEventArgs const& args);

		void OnViewChanged(winrt::IInspectable const& sender, winrt::ScrollViewerViewChangedEventArgs const& e);

		void OnSizeChanged(winrt::IInspectable const& sender, winrt::SizeChangedEventArgs const& e);

		void UpdateScrollButtonsState();

		void OnDecrementScrollViewer(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void OnIncrementScrollViewer(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void UpdateOptionsFlyoutState();

		tracker_ref<winrt::Panel> _panel{ this };
		tracker_ref<winrt::ScrollViewer> _scrollViewer{ this };
		tracker_ref<winrt::ButtonBase> _decrementButton{ this };
		tracker_ref<winrt::ButtonBase> _incrementButton{ this };
		winrt::IObservableVector<winrt::UIElement> _items{ nullptr };

		winrt::event_token _panelSizeChangedToken;
		winrt::event_token _incrementButtonClickToken;
		winrt::event_token _decrementButtonClickToken;
		winrt::event_token _scrollViewerViewChangedToken;
		winrt::event_token _scrollViewerSizeChangedToken;
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct Ribbon : RibbonT<Ribbon, implementation::Ribbon>
	{
		Ribbon()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
