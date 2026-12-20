#pragma once

#include "ImplicitAnimationSet.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>
#include "Interfaces/IImplicitTimeline.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <unordered_map>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
}

namespace winrt::XamlToolkit::WinUI::Animations::implementation
{
	struct ImplicitAnimationSet : ReferenceTracker<ImplicitAnimationSet, ImplicitAnimationSetT>
	{
		ImplicitAnimationSet();

		~ImplicitAnimationSet();

		winrt::weak_ref<winrt::UIElement> ParentReference() const noexcept;
		void ParentReference(winrt::weak_ref<winrt::UIElement> const& value) noexcept;

		winrt::CompositionAnimationGroup GetCompositionAnimationGroup(winrt::UIElement const& element);
		winrt::ImplicitAnimationCollection GetImplicitAnimationCollection(winrt::UIElement const& element);

		xtk::untyped_event<winrt::IInspectable> AnimationsChanged{ this };

	private:
		winrt::weak_ref<winrt::UIElement> _parent;
		std::unordered_map<void*, winrt::event_token> _itemsEventTokens;

		void OnVectorChanged(winrt::IObservableVector<winrt::DependencyObject> const& sender, winrt::IVectorChangedEventArgs const& event);
		void RaiseAnimationsChanged(winrt::IInspectable const& sender, winrt::IInspectable const& e);
	};
}

namespace winrt::XamlToolkit::WinUI::Animations::factory_implementation
{
	struct ImplicitAnimationSet : ImplicitAnimationSetT<ImplicitAnimationSet, implementation::ImplicitAnimationSet>
	{
		ImplicitAnimationSet()
		{
			::winrt::XamlToolkit::WinUI::Animations::implementation::EnsureProperties();
		}
	};
}
