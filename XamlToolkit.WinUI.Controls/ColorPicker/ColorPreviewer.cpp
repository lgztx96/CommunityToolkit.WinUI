#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <string>
#endif
#include "ColorPreviewer.h"
#if __has_include("Primitives.ColorPreviewer.g.cpp")
#include "Primitives.ColorPreviewer.g.cpp"
#endif
#include <xtk/ToolkitProfilerTracing.h>
#include "ColorPickerRenderingHelpers.h"
#include "AccentColorConverter.h"

namespace winrt::XamlToolkit::WinUI::Controls::Primitives::implementation
{
	GlobalDependencyProperty ColorPreviewer::HsvColorProperty{ nullptr };

	GlobalDependencyProperty ColorPreviewer::ShowAccentColorsProperty{ nullptr };

	ColorPreviewer::ColorPreviewer()
	{
		DefaultStyleKey(winrt::box_value(winrt::xaml_typename<class_type>()));
		XAMLTOOLKIT_TRACE_OBJECT_CREATED(winrt::name_of<class_type>());
	}

	ColorPreviewer::~ColorPreviewer()
	{
		XAMLTOOLKIT_TRACE_OBJECT_DESTROYED(winrt::name_of<class_type>());
	}

	winrt::fire_and_forget ColorPreviewer::final_release(std::unique_ptr<ColorPreviewer> self)
	{
		try
		{
			co_await wil::resume_foreground(self->DispatcherQueue());

			self->ConnectEvents(false);
		}
		catch (winrt::hresult_error const& e)
		{
			if (e.code() != RPC_E_WRONG_THREAD)
			{
				throw;
			}
		}
	}

	void ColorPreviewer::ConnectEvents(bool connected)
	{
		if (connected && !eventsConnected)
		{
			// Add all events
			if (auto border = CheckeredBackgroundBorder.safe_get())
			{
				checkeredLoadedToken = border.Loaded({ this, &ColorPreviewer::CheckeredBackgroundBorder_Loaded });
			}

			if (auto border = N1PreviewBorder.safe_get())
			{
				n1PointerPressedToken = border.PointerPressed({ this, &ColorPreviewer::PreviewBorder_PointerPressed });
			}

			if (auto border = N2PreviewBorder.safe_get())
			{
				n2PointerPressedToken = border.PointerPressed({ this, &ColorPreviewer::PreviewBorder_PointerPressed });
			}

			if (auto border = P1PreviewBorder.safe_get())
			{
				p1PointerPressedToken = border.PointerPressed({ this, &ColorPreviewer::PreviewBorder_PointerPressed });
			}

			if (auto border = P2PreviewBorder.safe_get())
			{
				p2PointerPressedToken = border.PointerPressed({ this, &ColorPreviewer::PreviewBorder_PointerPressed });
			}

			eventsConnected = true;
		}
		else if (!connected && eventsConnected)
		{
			// Remove all events
			if (auto border = CheckeredBackgroundBorder.safe_get())
			{
				border.Loaded(checkeredLoadedToken);
			}
			if (auto border = N1PreviewBorder.safe_get())
			{
				border.PointerPressed(n1PointerPressedToken);
			}
			if (auto border = N2PreviewBorder.safe_get())
			{
				border.PointerPressed(n2PointerPressedToken);
			}
			if (auto border = P1PreviewBorder.safe_get())
			{
				border.PointerPressed(p1PointerPressedToken);
			}
			if (auto border = P2PreviewBorder.safe_get())
			{
				border.PointerPressed(p2PointerPressedToken);
			}

			eventsConnected = false;
		}
	}

	void ColorPreviewer::OnApplyTemplate()
	{
		// Remove any existing events present if the control was previously loaded then unloaded
		ConnectEvents(false);

		CheckeredBackgroundBorder = GetTemplateChild(L"CheckeredBackgroundBorder").try_as<winrt::Border>();

		N1PreviewBorder = GetTemplateChild(L"N1PreviewBorder").try_as<winrt::Border>();
		N2PreviewBorder = GetTemplateChild(L"N2PreviewBorder").try_as<winrt::Border>();
		P1PreviewBorder = GetTemplateChild(L"P1PreviewBorder").try_as<winrt::Border>();
		P2PreviewBorder = GetTemplateChild(L"P2PreviewBorder").try_as<winrt::Border>();

		// Must connect after controls are resolved
		ConnectEvents(true);

		base_type::OnApplyTemplate();
	}

	void ColorPreviewer::OnDependencyPropertyChanged([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::DependencyPropertyChangedEventArgs const& args)
	{
		winrt::VisualStateManager::GoToState(*this, ShowAccentColors() ? L"AccentColorsVisible" : L"AccentColorsCollapsed", true);
	}

	void ColorPreviewer::OnColorChangeRequested(winrt::XamlToolkit::WinUI::HsvColor color)
	{
		ColorChangeRequested.invoke(*this, color);
	}

	winrt::fire_and_forget ColorPreviewer::CheckeredBackgroundBorder_Loaded(winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
		if (const auto border = sender.try_as<winrt::Border>())
		{
			const int width = static_cast<int>(border.ActualWidth());
			const int height = static_cast<int>(border.ActualHeight());

			const auto& bitmap = co_await ColorPickerRenderingHelpers::CreateCheckeredBitmapAsync(
				width,
				height,
				ColorPickerRenderingHelpers::CheckerBackgroundColor());

			if (bitmap)
			{
				border.Background(ColorPickerRenderingHelpers::BitmapToBrush(bitmap, width, height));
			}
		}
	}

	void ColorPreviewer::PreviewBorder_PointerPressed(winrt::IInspectable const& sender, [[maybe_unused]] winrt::PointerRoutedEventArgs const& e)
	{
		if (const auto border = sender.try_as<winrt::Border>())
		{
			int accentStep = 0;
			const auto hsvColor = HsvColor();

			// Get the value component delta
			try
			{
				if (const auto tag = border.Tag().try_as<winrt::hstring>())
				{
					accentStep = std::stoi({ tag->data(), tag->size() });
				}
			}
			catch (...)
			{
			}

			auto newHsvColor = winrt::XamlToolkit::WinUI::Controls::AccentColorConverter::GetAccent(hsvColor, accentStep);
			OnColorChangeRequested(newHsvColor);
		}
	}
}
