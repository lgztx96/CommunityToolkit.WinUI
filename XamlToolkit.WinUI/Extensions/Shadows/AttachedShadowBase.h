#pragma once

#include "AttachedShadowBase.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include "AttachedShadowElementContext.h"
#include "Extensions/Text/StringExtensions.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <vector>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::UI;
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct AttachedShadowBase : ReferenceTracker<AttachedShadowBase, AttachedShadowBaseT>
	{
		AttachedShadowBase();

		~AttachedShadowBase();

		static void EnsureProperties();

		static GlobalDependencyProperty ShadowElementContextProperty;

		static void OnDependencyPropertyChanged(winrt::IInspectable const& sender, winrt::DependencyPropertyChangedEventArgs const& args);

		static GlobalDependencyProperty BlurRadiusProperty;

		double BlurRadius() const { return winrt::unbox_value<double>(GetValue(BlurRadiusProperty())); }
		void BlurRadius(double value) const { SetValue(BlurRadiusProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty ColorProperty;

		winrt::Color Color() const { return winrt::unbox_value<winrt::Color>(GetValue(ColorProperty())); }
		void Color(winrt::Color value) const { SetValue(ColorProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty OffsetProperty;

		winrt::hstring Offset() const { return winrt::unbox_value<winrt::hstring>(GetValue(OffsetProperty())); }
		void Offset(winrt::hstring value) const { SetValue(OffsetProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty OpacityProperty;

		double Opacity() const { return winrt::unbox_value<double>(GetValue(OpacityProperty())); }
		void Opacity(double value) const { SetValue(OpacityProperty(), winrt::box_value(value)); }

		void ConnectElement(winrt::FrameworkElement const& element);

		void DisconnectElement(winrt::FrameworkElement const& element);

		winrt::XamlToolkit::WinUI::AttachedShadowElementContext GetElementContext(winrt::FrameworkElement const& element);

		virtual bool SupportsOnSizeChangedEvent() const noexcept;

		virtual void OnSizeChanged(
			winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context,
			winrt::Size newSize,
			winrt::Size previousSize);

		virtual void OnElementContextInitialized(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		virtual void OnElementContextUninitialized(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		winrt::IVector<winrt::XamlToolkit::WinUI::AttachedShadowElementContext> EnumerateElementContexts();

		virtual void SetElementChildVisual(XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		void CallPropertyChangedForEachElement(winrt::DependencyProperty const& property, winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue);

		virtual winrt::CompositionBrush GetShadowMask(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		virtual winrt::CompositionClip GetShadowClip(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		void UpdateShadowMask(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		void UpdateShadowClip(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context);

		virtual void OnPropertyChanged(winrt::XamlToolkit::WinUI::AttachedShadowElementContext const& context, winrt::DependencyProperty const& property, winrt::IInspectable const& oldValue, winrt::IInspectable const& newValue);

	private:
		std::vector<winrt::weak_ref<winrt::XamlToolkit::WinUI::AttachedShadowElementContext>> _elementContexts;

		void PurgeExpiredContexts();

		winrt::XamlToolkit::WinUI::AttachedShadowElementContext GetShadowContext(winrt::FrameworkElement const& element) const;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct AttachedShadowBase : AttachedShadowBaseT<AttachedShadowBase, implementation::AttachedShadowBase>
	{
		AttachedShadowBase()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
