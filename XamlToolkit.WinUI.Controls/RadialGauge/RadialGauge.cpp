#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <cmath>
#include <format>
#endif
#include "RadialGauge.h"
#if __has_include("RadialGauge.g.cpp")
#include "RadialGauge.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "RadialGaugeAutomationPeer.h"

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Media;
	using namespace ::winrt::Microsoft::UI::Xaml::Shapes;
	using namespace ::winrt::Windows::Foundation::Numerics;
	using namespace ::winrt::XamlToolkit::WinUI::Helpers;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation;
	using namespace ::winrt::Microsoft::UI::Xaml::Automation::Peers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	RadialGauge::RadialGauge()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));

		SmallChange(1);
		LargeChange(10);

		SetKeyboardAccelerators();
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	RadialGauge::~RadialGauge()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	void RadialGauge::RadialGauge_Unloaded([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		// TODO: We should just use a WeakEventListener for ThemeChanged here, but ours currently doesn't support it.
		// See proposal for general helper here: https://github.com/XamlToolkit/dotnet/issues/404
		ThemeListener.ThemeChanged(_themeChangedToken);

		PointerReleased(_pointerReleasedToken);
		IsEnabledChanged(_isEnabledChangedToken);
		Unloaded(_unloadedToken);
	}

	void RadialGauge::OnApplyTemplate()
	{
		ThemeListener.ThemeChanged(_themeChangedToken);

		PointerReleased(_pointerReleasedToken);
		IsEnabledChanged(_isEnabledChangedToken);
		Unloaded(_unloadedToken);

		// Remember local brushes.
		_needleBrush = ReadLocalValue(NeedleBrushProperty).try_as<winrt::SolidColorBrush>();
		_needleBorderBrush = ReadLocalValue(NeedleBorderBrushProperty).try_as<winrt::SolidColorBrush>();
		_trailBrush = ReadLocalValue(TrailBrushProperty).try_as<winrt::SolidColorBrush>();
		_scaleBrush = ReadLocalValue(ScaleBrushProperty).try_as<winrt::SolidColorBrush>();
		_scaleTickBrush = ReadLocalValue(ScaleTickBrushProperty).try_as<winrt::SolidColorBrush>();
		_tickBrush = ReadLocalValue(TickBrushProperty).try_as<winrt::SolidColorBrush>();
		_foreground = ReadLocalValue(winrt::Control::ForegroundProperty()).try_as<winrt::SolidColorBrush>();

		_pointerReleasedToken = PointerReleased({ this, &RadialGauge::RadialGauge_PointerReleased });
		_themeChangedToken = ThemeListener.ThemeChanged({ get_weak(), &RadialGauge::ThemeListener_ThemeChanged });
		_isEnabledChangedToken = IsEnabledChanged({ this, &RadialGauge::RadialGauge_IsEnabledChanged });
		_unloadedToken = Unloaded({ this, &RadialGauge::RadialGauge_Unloaded });

		// Apply color scheme.
		OnColorsChanged();
		OnUnitChanged(*this);
		OnEnabledChanged();
		OnInteractivityChanged(*this);
		base_type::OnApplyTemplate();
	}

	void RadialGauge::ThemeListener_ThemeChanged([[maybe_unused]] struct ThemeListener const& sender)
	{
		OnColorsChanged();
	}

	void RadialGauge::RadialGauge_IsEnabledChanged([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		OnEnabledChanged();
	}

	AutomationPeer RadialGauge::OnCreateAutomationPeer()
	{
		return winrt::make<RadialGaugeAutomationPeer>(*this);
	}

	void RadialGauge::OnMinimumChanged(double oldMinimum, double newMinimum)
	{
		base_type::OnMinimumChanged(oldMinimum, newMinimum);
		OnScaleChanged(*this);
	}

	void RadialGauge::OnMaximumChanged(double oldMaximum, double newMaximum)
	{
		base_type::OnMaximumChanged(oldMaximum, newMaximum);
		OnScaleChanged(*this);
	}

	void RadialGauge::OnValueChanged(double oldValue, double newValue)
	{
		OnValueChanged(*this);
		base_type::OnValueChanged(oldValue, newValue);
		if (winrt::AutomationPeer::ListenerExists(winrt::AutomationEvents::LiveRegionChanged))
		{
			if (auto peer = winrt::FrameworkElementAutomationPeer::FromElement(*this)
								.try_as<winrt::XamlToolkit::WinUI::Controls::RadialGaugeAutomationPeer>())
			{
				peer.RaiseValueChangedEvent(oldValue, newValue);
			}
		}
	}

	void RadialGauge::OnValueChanged(winrt::DependencyObject const& d)
	{
		auto control = d.try_as<class_type>();
		auto radialGauge = winrt::get_self<RadialGauge>(control);

		auto value = radialGauge->Value();
		if (!std::isnan(value))
		{
			const auto stepSize = radialGauge->StepSize();
			if (stepSize != 0)
			{
				value = radialGauge->RoundToMultiple(value, stepSize);
				radialGauge->Value(value);
			}

			const auto scalePadding = radialGauge->ScalePadding();
			const auto scaleWidth = radialGauge->ScaleWidth();
			auto middleOfScale = 100 - scalePadding - (scaleWidth / 2);
			if (middleOfScale >= 0)
			{
				auto valueText = radialGauge->GetTemplateChild(ValueTextPartName).try_as<winrt::TextBlock>();
				const auto valueAngle = radialGauge->ValueToAngle(value);
				radialGauge->ValueAngle(valueAngle);

				// Needle
				if (radialGauge->_needle)
				{
					radialGauge->_needle.get().RotationAngleInDegrees(static_cast<float>(valueAngle));
				}

				// Trail
				auto trail = radialGauge->GetTemplateChild(TrailPartName).try_as<winrt::Path>();
				if (trail)
				{
					const auto normalizedMinAngle = radialGauge->NormalizedMinAngle();
					if (valueAngle > normalizedMinAngle)
					{
						trail.Visibility(winrt::Visibility::Visible);

						if (valueAngle - normalizedMinAngle == 360)
						{
							// Draw full circle.
							winrt::EllipseGeometry eg;
							eg.Center(Point(100, 100));
							const auto radius = 100 - scalePadding - (scaleWidth / 2);
							eg.RadiusX(radius);
							eg.RadiusY(radius);
							trail.Data(eg);
						}
						else
						{
							// Draw arc.
							winrt::PathGeometry pg;
							winrt::PathFigure pf;
							pf.IsClosed(false);
							pf.StartPoint(radialGauge->ScalePoint(normalizedMinAngle, middleOfScale));

							winrt::ArcSegment seg;
							seg.SweepDirection(winrt::SweepDirection::Clockwise);
							seg.IsLargeArc(valueAngle > (180 + normalizedMinAngle));
							seg.Size(winrt::Size(static_cast<float>(middleOfScale), static_cast<float>(middleOfScale)));
							seg.Point(radialGauge->ScalePoint(std::min<double>(valueAngle, radialGauge->NormalizedMaxAngle()), middleOfScale)); // On overflow, stop trail at MaxAngle.

							pf.Segments().Append(seg);
							pg.Figures().Append(pf);
							trail.Data(pg);
						}
					}
					else
					{
						trail.Visibility(winrt::Visibility::Collapsed);
					}
				}

				// Value Text
				if (valueText)
				{
					auto args = std::make_wformat_args(value);
					auto text = std::vformat(std::wstring_view(radialGauge->ValueStringFormat()), args);
					valueText.Text(text);
				}
				winrt::ToolTipService::SetToolTip(control, winrt::box_value(value));
			}
		}
	}

	void RadialGauge::OnInteractivityChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		OnInteractivityChanged(d);
	}

	void RadialGauge::OnInteractivityChanged(winrt::DependencyObject const& d)
	{
		auto control = d.try_as<class_type>();
		auto radialGauge = winrt::get_self<RadialGauge>(control);

		if (radialGauge->IsInteractive())
		{
			radialGauge->_tappedToken = radialGauge->Tapped({ radialGauge->get_weak(), &RadialGauge::RadialGauge_Tapped });
			radialGauge->_manipulationDeltaToken = radialGauge->ManipulationDelta({ radialGauge->get_weak(), &RadialGauge::RadialGauge_ManipulationDelta });
			radialGauge->ManipulationMode(winrt::ManipulationModes::TranslateX | winrt::ManipulationModes::TranslateY);
		}
		else
		{
			radialGauge->Tapped(radialGauge->_tappedToken);
			radialGauge->ManipulationDelta(radialGauge->_manipulationDeltaToken);
			radialGauge->ManipulationMode(winrt::ManipulationModes::None);
		}
	}

	void RadialGauge::OnScaleChanged(winrt::DependencyObject const& d)
	{
		auto control = d.try_as<class_type>();
		auto radialGauge = winrt::get_self<RadialGauge>(control);

		radialGauge->UpdateNormalizedAngles();

		if (auto scale = radialGauge->GetTemplateChild(ScalePartName).try_as<winrt::Path>())
		{
			const auto normalizedMinAngle = radialGauge->NormalizedMinAngle();
			const auto normalizedMaxAngle = radialGauge->NormalizedMaxAngle();
			const auto scalePadding = radialGauge->ScalePadding();
			const auto scaleWidth = radialGauge->ScaleWidth();

			if (normalizedMaxAngle - normalizedMinAngle == 360)
			{
				// Draw full circle.
				winrt::EllipseGeometry eg;
				eg.Center(Point(100, 100));
				const auto radius = 100 - scalePadding - (scaleWidth / 2);
				eg.RadiusX(radius);

				eg.RadiusY(radius);
				scale.Data(eg);
			}
			else
			{
				// Draw arc.
				winrt::PathGeometry pg;
				winrt::PathFigure pf;
				pf.IsClosed(false);

				auto middleOfScale = 100 - scalePadding - (scaleWidth / 2);
				pf.StartPoint(radialGauge->ScalePoint(normalizedMinAngle, middleOfScale));
				winrt::ArcSegment seg;

				seg.SweepDirection(winrt::SweepDirection::Clockwise);
				seg.IsLargeArc(normalizedMaxAngle > (normalizedMinAngle + 180));
				seg.Size(winrt::Size(static_cast<float>(middleOfScale), static_cast<float>(middleOfScale)));
				seg.Point(radialGauge->ScalePoint(normalizedMaxAngle, middleOfScale));

				pf.Segments().Append(seg);
				pg.Figures().Append(pf);
				scale.Data(pg);
			}

			if (!DesignTimeHelpers::IsRunningInLegacyDesignerMode())
			{
				OnFaceChanged(control);
			}
		}
	}

	void RadialGauge::OnFaceChanged(winrt::DependencyObject const& d)
	{
		auto control = d.try_as<class_type>();
		auto radialGauge = winrt::get_self<RadialGauge>(control);

		auto container = radialGauge->GetTemplateChild(ContainerPartName).try_as<winrt::Grid>();

		if (container == nullptr || DesignTimeHelpers::IsRunningInLegacyDesignerMode())
		{
			// Bad template.
			return;
		}

		// TO DO: Replace with _radialGauge->_root = container.GetVisual();
		auto compositor = winrt::CompositionTarget::GetCompositorForCurrentThread();
		auto root = compositor.CreateContainerVisual();
		winrt::ElementCompositionPreview::SetElementChildVisual(container, root);
		radialGauge->_root = root;
		//

		const auto rootChildren = radialGauge->_root.get().Children();
		rootChildren.RemoveAll();
		radialGauge->_compositor = compositor;

		const auto gaugeHeight = static_cast<float>(radialGauge->Height());
		const auto gaugeWidth = static_cast<float>(radialGauge->Width());
		const auto tickSpacing = radialGauge->TickSpacing();

		if (tickSpacing > 0)
		{
			const auto minimum = radialGauge->Minimum();
			const auto maximum = radialGauge->Maximum();
			const auto tickBrush = radialGauge->TickBrush();

			// Ticks.
			const auto tickWidth = static_cast<float>(radialGauge->TickWidth());
			const auto tickLength = static_cast<float>(radialGauge->TickLength());
			const auto tickCornerRadius = static_cast<float>(radialGauge->TickCornerRadius());
			const auto tickPadding = static_cast<float>(radialGauge->TickPadding());

			auto tick = radialGauge->_compositor.CreateShapeVisual();
			tick.Size(winrt::float2(gaugeHeight, gaugeWidth));
			tick.BorderMode(winrt::CompositionBorderMode::Soft);
			tick.Opacity((float)tickBrush.Opacity());

			auto roundedTickRectangle = radialGauge->_compositor.CreateRoundedRectangleGeometry();
			roundedTickRectangle.Size(winrt::float2(tickWidth, tickLength));
			roundedTickRectangle.CornerRadius(winrt::float2(tickCornerRadius, tickCornerRadius));

			for (double i = minimum; i <= maximum; i += tickSpacing)
			{
				auto tickSpriteShape = radialGauge->_compositor.CreateSpriteShape(roundedTickRectangle);
				tickSpriteShape.FillBrush(radialGauge->_compositor.CreateColorBrush(tickBrush.Color()));
				tickSpriteShape.Offset(winrt::float2(100 - (tickWidth / 2), tickPadding));
				tickSpriteShape.CenterPoint(winrt::float2(tickWidth / 2, 100 - tickPadding));
				tickSpriteShape.RotationAngleInDegrees((float)radialGauge->ValueToAngle(i));
				tick.Shapes().Append(tickSpriteShape);
			}

			rootChildren.InsertAtTop(tick);

			// Scale Ticks.
			const auto scaleTickBrush = radialGauge->ScaleTickBrush();
			const auto scaleTickWidth = static_cast<float>(radialGauge->ScaleTickWidth());
			const auto scaleTickLength = static_cast<float>(radialGauge->ScaleTickLength());
			const auto scaleTickCornerRadius = static_cast<float>(radialGauge->ScaleTickCornerRadius());
			const auto scalePadding = static_cast<float>(radialGauge->ScalePadding());

			auto scaleTick = radialGauge->_compositor.CreateShapeVisual();
			scaleTick.Size(winrt::float2(gaugeHeight, gaugeWidth));
			scaleTick.BorderMode(winrt::CompositionBorderMode::Soft);
			scaleTick.Opacity(static_cast<float>(scaleTickBrush.Opacity()));

			auto roundedScaleTickRectangle = radialGauge->_compositor.CreateRoundedRectangleGeometry();
			roundedScaleTickRectangle.Size(winrt::float2(scaleTickWidth, scaleTickLength));
			roundedScaleTickRectangle.CornerRadius(winrt::float2(scaleTickCornerRadius, scaleTickCornerRadius));

			for (double i = minimum; i <= maximum; i += tickSpacing)
			{
				auto scaleTickSpriteShape = radialGauge->_compositor.CreateSpriteShape(roundedScaleTickRectangle);
				scaleTickSpriteShape.FillBrush(radialGauge->_compositor.CreateColorBrush(scaleTickBrush.Color()));
				scaleTickSpriteShape.Offset(winrt::float2(100 - (scaleTickWidth / 2), scalePadding));
				scaleTickSpriteShape.CenterPoint(winrt::float2(scaleTickWidth / 2, 100 - scalePadding));
				scaleTickSpriteShape.RotationAngleInDegrees(static_cast<float>(radialGauge->ValueToAngle(i)));
				scaleTick.Shapes().Append(scaleTickSpriteShape);
			}
			rootChildren.InsertAtTop(scaleTick);
		}

		// Needle.
		const auto needleBrush = radialGauge->NeedleBrush();
		const auto needleWidth = static_cast<float>(radialGauge->NeedleWidth());
		const auto needleLength = static_cast<float>(radialGauge->NeedleLength());

		auto shapeVisual = radialGauge->_compositor.CreateShapeVisual();
		shapeVisual.Size(winrt::float2(gaugeHeight, gaugeWidth));
		shapeVisual.BorderMode(winrt::CompositionBorderMode::Soft);
		shapeVisual.Opacity(static_cast<float>(needleBrush.Opacity()));
		auto roundedNeedleRectangle = radialGauge->_compositor.CreateRoundedRectangleGeometry();
		roundedNeedleRectangle.Size(winrt::float2(needleWidth, needleLength));
		roundedNeedleRectangle.CornerRadius(winrt::float2(needleWidth / 2, needleWidth / 2));
		radialGauge->_needle = radialGauge->_compositor.CreateSpriteShape(roundedNeedleRectangle);
		radialGauge->_needle.get().FillBrush(radialGauge->_compositor.CreateColorBrush(needleBrush.Color()));
		radialGauge->_needle.get().CenterPoint(winrt::float2(needleWidth / 2, needleLength));
		radialGauge->_needle.get().Offset(winrt::float2(100 - (needleWidth / 2), 100 - needleLength));
		radialGauge->_needle.get().StrokeThickness(static_cast<float>(radialGauge->NeedleBorderThickness()));
		radialGauge->_needle.get().StrokeBrush(radialGauge->_compositor.CreateColorBrush(radialGauge->NeedleBorderBrush().Color()));
		shapeVisual.Shapes().Append(radialGauge->_needle);

		rootChildren.InsertAtTop(shapeVisual);

		OnValueChanged(control);
	}

	void RadialGauge::OnColorsChanged()
	{
		if (ThemeListener.IsHighContrast())
		{
			// Apply High Contrast Theme.
			ClearBrush(_needleBrush, NeedleBrushProperty);
			ClearBrush(_needleBorderBrush, NeedleBorderBrushProperty);
			ClearBrush(_trailBrush, TrailBrushProperty);
			ClearBrush(_scaleBrush, ScaleBrushProperty);
			ClearBrush(_scaleTickBrush, ScaleTickBrushProperty);
			ClearBrush(_tickBrush, TickBrushProperty);
			ClearBrush(_foreground, winrt::Control::ForegroundProperty());
		}
		else
		{
			// Apply User Defined or Default Theme.
			RestoreBrush(_needleBrush, NeedleBrushProperty);
			RestoreBrush(_needleBorderBrush, NeedleBorderBrushProperty);
			RestoreBrush(_trailBrush, TrailBrushProperty);
			RestoreBrush(_scaleBrush, ScaleBrushProperty);
			RestoreBrush(_scaleTickBrush, ScaleTickBrushProperty);
			RestoreBrush(_tickBrush, TickBrushProperty);
			RestoreBrush(_foreground, winrt::Control::ForegroundProperty());
		}

		OnScaleChanged(*this);
	}

	void RadialGauge::OnEnabledChanged()
	{
		winrt::VisualStateManager::GoToState(*this, IsEnabled() ? NormalState : DisabledState, true);
		// OnColorsChanged();
	}

	void RadialGauge::OnUnitChanged(winrt::DependencyObject const& d)
	{
		auto control = d.try_as<class_type>();
		auto radialGauge = winrt::get_self<RadialGauge>(control);

		if (auto unitTextBlock = radialGauge->GetTemplateChild(UnitTextPartName).try_as<winrt::TextBlock>())
		{
			if (radialGauge->Unit().empty())
			{
				unitTextBlock.Visibility(winrt::Visibility::Collapsed);
			}
			else
			{
				unitTextBlock.Visibility(winrt::Visibility::Visible);
			}
		}
	}

	void RadialGauge::ClearBrush(winrt::Brush const& brush, winrt::DependencyProperty const& prop)
	{
		if (brush)
		{
			ClearValue(prop);
		}
	}

	void RadialGauge::RestoreBrush(winrt::Brush const& source, winrt::DependencyProperty const& prop)
	{
		if (source)
		{
			SetValue(prop, source);
		}
	}

	void RadialGauge::UpdateNormalizedAngles()
	{
		auto result = Mod(MinAngle(), 360);

		if (result >= 180)
		{
			result = result - 360;
		}

		_normalizedMinAngle = result;

		result = Mod(MaxAngle(), 360);

		if (result < 180)
		{
			result = result + 360;
		}

		if (result > NormalizedMinAngle() + 360)
		{
			result = result - 360;
		}

		_normalizedMaxAngle = result;
	}

	void RadialGauge::SetGaugeValueFromPoint(winrt::Point const& p)
	{
		winrt::Point pt(static_cast<float>(p.X - (ActualWidth() / 2)), static_cast<float>(-p.Y + (ActualHeight() / 2)));

		auto angle = std::atan2(pt.X, pt.Y) / Degrees2Radians;
		auto divider = Mod(NormalizedMaxAngle() - NormalizedMinAngle(), 360);
		if (divider == 0)
		{
			divider = 360;
		}

		auto value = Minimum() + ((Maximum() - Minimum()) * Mod(angle - NormalizedMinAngle(), 360) / divider);
		if (value < Minimum() || value > Maximum())
		{
			// Ignore positions outside the scale angle.
			return;
		}

		Value(RoundToMultiple(value, StepSize()));
	}

	winrt::Point RadialGauge::ScalePoint(double angle, double middleOfScale)
	{
		return winrt::Point(
			static_cast<float>(100 + (std::sin(Degrees2Radians * angle) * middleOfScale)),
			static_cast<float>(100 - (std::cos(Degrees2Radians * angle) * middleOfScale)));
	}

	double RadialGauge::ValueToAngle(double value)
	{
		// Off-scale on the left.
		if (value < Minimum())
		{
			return MinAngle();
		}

		// Off-scale on the right.
		if (value > Maximum())
		{
			return MaxAngle();
		}

		return ((value - Minimum()) / (Maximum() - Minimum()) * (NormalizedMaxAngle() - NormalizedMinAngle())) + NormalizedMinAngle();
	}

	double RadialGauge::Mod(double number, double divider)
	{
		auto result = std::fmod(number, divider);
		result = result < 0 ? result + divider : result;
		return result;
	}

	double RadialGauge::RoundToMultiple(double number, double multiple)
	{
		auto modulo = std::fmod(number, multiple);
		if (std::isnan(modulo))
		{
			return number;
		}

		if ((multiple - modulo) <= modulo)
		{
			modulo = multiple - modulo;
		}
		else
		{
			modulo *= -1;
		}

		return number + modulo;
	}

	void RadialGauge::OnUnitChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		OnUnitChanged(d);
	}

	void RadialGauge::OnScaleChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		OnScaleChanged(d);
	}

	void RadialGauge::OnFaceChanged(winrt::DependencyObject const& d, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (!DesignTimeHelpers::IsRunningInLegacyDesignerMode())
		{
			OnFaceChanged(d);
		}
	}
}
