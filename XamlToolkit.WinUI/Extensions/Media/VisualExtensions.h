#pragma once

#include "VisualExtensions.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <limits>
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Composition.h>
#endif

namespace winrt
{
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Composition;
	using namespace ::winrt::Microsoft::UI::Xaml::Hosting;
	using namespace ::winrt::Windows::Foundation::Numerics;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct VisualExtensions
	{
		static void EnsureProperties();

		static winrt::Visual GetVisual(winrt::UIElement const& element);

		static winrt::hstring GetAnchorPoint(winrt::DependencyObject const& obj);

		static void SetAnchorPoint(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetCenterPoint(winrt::DependencyObject const& obj);

		static void SetCenterPoint(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetOffset(winrt::DependencyObject const& obj);

		static void SetOffset(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetTranslation(winrt::DependencyObject const& obj);

		static void SetTranslation(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static double GetOpacity(winrt::DependencyObject const& obj);

		static void SetOpacity(winrt::DependencyObject const& obj, double value);

		static double GetRotationAngle(winrt::DependencyObject const& obj);

		static void SetRotationAngle(winrt::DependencyObject const& obj, double value);

		static double GetRotationAngleInDegrees(winrt::DependencyObject const& obj);

		static void SetRotationAngleInDegrees(winrt::DependencyObject const& obj, double value);

		static winrt::hstring GetRotationAxis(winrt::DependencyObject const& obj);

		static void SetRotationAxis(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetScale(winrt::DependencyObject const& obj);

		static void SetScale(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetSize(winrt::DependencyObject const& obj);

		static void SetSize(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static winrt::hstring GetNormalizedCenterPoint(winrt::DependencyObject const& obj);

		static void SetNormalizedCenterPoint(winrt::DependencyObject const& obj, winrt::hstring const& value);

		static void OnAnchorPointChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnCenterPointChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnOffsetChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnTranslationChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnOpacityChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnRotationAngleChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnRotationAngleInDegreesChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnRotationAxisChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnScaleChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnSizeChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		static void OnNormalizedCenterPointChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		// AnchorPoint
		static inline GlobalDependencyProperty AnchorPointProperty;

		// CenterPoint
		static inline GlobalDependencyProperty CenterPointProperty;

		// Offset
		static inline GlobalDependencyProperty OffsetProperty;

		// Translation
		static inline GlobalDependencyProperty TranslationProperty;

		// Opacity
		static inline GlobalDependencyProperty OpacityProperty;

		// RotationAngle
		static inline GlobalDependencyProperty RotationAngleProperty;

		// RotationAngleInDegrees
		static inline GlobalDependencyProperty RotationAngleInDegreesProperty;

		// RotationAxis
		static inline GlobalDependencyProperty RotationAxisProperty;

		// Scale
		static inline GlobalDependencyProperty ScaleProperty;

		// Size
		static inline GlobalDependencyProperty SizeProperty;

		// NormalizedCenterPoint
		static inline GlobalDependencyProperty NormalizedCenterPointProperty;

	private:
		static winrt::hstring GetAnchorPointForElement(winrt::UIElement const& element);

		static void SetAnchorPointForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static winrt::hstring GetCenterPointForElement(winrt::UIElement const& element);

		static void SetCenterPointForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static winrt::hstring GetOffsetForElement(winrt::UIElement const& element);

		static void SetOffsetForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static winrt::hstring GetTranslationForElement(winrt::UIElement const& element);

		static void SetTranslationForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static double GetOpacityForElement(winrt::UIElement const& element);

		static void SetOpacityForElement(double value, winrt::UIElement const& element);

		static double GetRotationAngleForElement(winrt::UIElement const& element);

		static void SetRotationAngleForElement(double value, winrt::UIElement const& element);

		static double GetRotationAngleInDegreesForElement(winrt::UIElement const& element);

		static void SetRotationAngleInDegreesForElement(double value, winrt::UIElement const& element);

		static winrt::hstring GetRotationAxisForElement(winrt::UIElement const& element);

		static void SetRotationAxisForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static winrt::hstring GetScaleForElement(winrt::UIElement const& element);

		static void SetScaleForElement(winrt::hstring const& value, winrt::UIElement const& element);

		static winrt::hstring GetSizeForElement(winrt::UIElement const& element);

		static void SetSizeForElement(winrt::hstring const& value, winrt::UIElement const& element);
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct VisualExtensions : VisualExtensionsT<VisualExtensions, implementation::VisualExtensions>
	{
		VisualExtensions()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
