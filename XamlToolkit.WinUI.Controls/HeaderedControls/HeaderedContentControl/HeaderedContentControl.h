#pragma once

#include "HeaderedContentControl.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct HeaderedContentControl : ReferenceTracker<HeaderedContentControl, HeaderedContentControlT>
	{
	private:
		static constexpr std::wstring_view PartHeaderPresenter = L"HeaderPresenter";

		static void OnOrientationChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnHeaderChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

	public:
		HeaderedContentControl();

		~HeaderedContentControl();

		void OnApplyTemplate();

		static void EnsureProperties();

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

		static inline GlobalDependencyProperty OrientationProperty;

		winrt::Orientation Orientation() const
		{
			return winrt::unbox_value<winrt::Orientation>(GetValue(OrientationProperty()));
		}

		void Orientation(winrt::Orientation const& value)
		{
			SetValue(OrientationProperty(), winrt::box_value(value));
		}

		virtual void OnHeaderChanged(winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue);

	private:
		void SetHeaderVisibility();

		void SetOrientation();
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct HeaderedContentControl : HeaderedContentControlT<HeaderedContentControl, implementation::HeaderedContentControl>
	{
		HeaderedContentControl()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
