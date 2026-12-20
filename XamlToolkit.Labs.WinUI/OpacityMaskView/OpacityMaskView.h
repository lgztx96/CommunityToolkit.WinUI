#pragma once

#include "OpacityMaskView.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Windows::Foundation::Numerics;
}

namespace winrt::XamlToolkit::Labs::WinUI::implementation
{
	struct OpacityMaskView : ReferenceTracker<OpacityMaskView, OpacityMaskViewT>
	{
		OpacityMaskView();

		~OpacityMaskView();

		static void EnsureProperties();

		winrt::UIElement OpacityMask() const;

		void OpacityMask(winrt::UIElement const& value);

		static void OnOpacityMaskChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static GlobalDependencyProperty OpacityMaskProperty;

		void OnApplyTemplate();

	private:
		static constexpr std::wstring_view ContentPresenterTemplateName = L"PART_ContentPresenter";
		static constexpr std::wstring_view MaskContainerTemplateName = L"PART_MaskContainer";
		static constexpr std::wstring_view RootGridTemplateName = L"PART_RootGrid";

		winrt::Compositor _compositor{ nullptr };
		tracker_ref<winrt::CompositionBrush> _mask{ this };
		tracker_ref<winrt::CompositionMaskBrush> _maskBrush{ this };
		static winrt::CompositionBrush GetVisualBrush(winrt::UIElement const& element);
	};
}

namespace winrt::XamlToolkit::Labs::WinUI::factory_implementation
{
	struct OpacityMaskView : OpacityMaskViewT<OpacityMaskView, implementation::OpacityMaskView>
	{
		OpacityMaskView()
		{
			::winrt::XamlToolkit::Labs::WinUI::implementation::EnsureProperties();
		}
	};
}
