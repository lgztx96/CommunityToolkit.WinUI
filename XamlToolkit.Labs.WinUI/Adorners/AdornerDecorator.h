#pragma once

#include "AdornerDecorator.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct AdornerDecorator : ReferenceTracker<AdornerDecorator, AdornerDecoratorT>
	{
		winrt::UIElement Child() const
		{
			return GetValue(ChildProperty()).try_as<winrt::UIElement>();
		}

		void Child(winrt::UIElement const& value)
		{
			SetValue(ChildProperty(), value);
		}

		static inline GlobalDependencyProperty ChildProperty;

		wil::single_threaded_rw_property<winrt::XamlToolkit::Labs::WinUI::AdornerLayer> AdornerLayer;

		AdornerDecorator();

		~AdornerDecorator();

		void OnApplyTemplate();

		static void EnsureProperties();

	private:
		static constexpr std::wstring_view PartAdornerLayer = L"AdornerLayer";
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct AdornerDecorator : AdornerDecoratorT<AdornerDecorator, implementation::AdornerDecorator>
	{
		AdornerDecorator()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
