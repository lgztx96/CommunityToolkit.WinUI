#pragma once

#include "RibbonGroup.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct RibbonGroup : ReferenceTracker<RibbonGroup, RibbonGroupT>
	{
		RibbonGroup();

		~RibbonGroup();

		static void EnsureProperties();

		virtual void OnApplyTemplate();

		static GlobalDependencyProperty ContentProperty;

		winrt::UIElement Content() const
		{
			return GetValue(ContentProperty()).try_as<winrt::UIElement>();
		}

		void Content(winrt::UIElement const& value)
		{
			SetValue(ContentProperty(), value);
		}

		static GlobalDependencyProperty LabelProperty;

		winrt::hstring Label() const
		{
			return winrt::unbox_value<winrt::hstring>(GetValue(LabelProperty()));
		}

		void Label(winrt::hstring const& value)
		{
			SetValue(LabelProperty(), winrt::box_value(value));
		}
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct RibbonGroup : RibbonGroupT<RibbonGroup, implementation::RibbonGroup>
	{
		RibbonGroup()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
