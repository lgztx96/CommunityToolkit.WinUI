#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "Brushes/AcrylicBrush.h"
#include "Brushes/BackdropBlurBrush.h"
#include "Brushes/BackdropGammaTransferBrush.h"
#include "Brushes/BackdropSaturationBrush.h"
#include "Brushes/BackdropSepiaBrush.h"
#include "Brushes/ImageBlendBrush.h"
#include "Brushes/PipelineBrush.h"
#include "Brushes/TilesBrush.h"
#include "Extensions/UIElementExtensions.h"
#include "Shadows/AttachedCardShadow.h"
#include "Visuals/PipelineVisualFactory.h"
#include "Animations/BlurEffectAnimation.h"
#include "Animations/ColorEffectAnimation.h"
#include "Animations/CrossFadeEffectAnimation.h"
#include "Animations/ExposureEffectAnimation.h"
#include "Animations/HueRotationEffectAnimation.h"
#include "Animations/OpacityEffectAnimation.h"
#include "Animations/SaturationEffectAnimation.h"
#include "Animations/SepiaEffectAnimation.h"

namespace winrt::XamlToolkit::WinUI::Media::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Media::implementation::AcrylicBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::BackdropBlurBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::BackdropGammaTransferBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::BackdropSaturationBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::BackdropSepiaBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::ImageBlendBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::PipelineBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::TilesBrush::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::UIElementExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::AttachedCardShadow::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::implementation::PipelineVisualFactory::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::BlurEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::ColorEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::CrossFadeEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::ExposureEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::HueRotationEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::OpacityEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::SaturationEffectAnimation::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Media::Animations::implementation::SepiaEffectAnimation::EnsureProperties();
		});
	}
}
