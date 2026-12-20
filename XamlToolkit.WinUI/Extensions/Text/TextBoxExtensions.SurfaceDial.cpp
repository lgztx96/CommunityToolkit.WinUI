#include "pch.h"
#include "winrt_module_imports.h"
#include "TextBoxExtensions.h"
#include "SurfaceDialOptions.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <algorithm>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#endif

namespace winrt::XamlToolkit::WinUI::implementation
{
	void TextBoxExtensions::OnSurfaceDialOptionsPropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e)
	{
		if (!IsSurfaceDialOptionsSupported())
		{
			return;
		}

		const auto textBox = d.try_as<winrt::TextBox>();
		if (!textBox)
		{
			return;
		}

		// Initialize our RadialController once
		auto& dialState = DialState();
		if (!dialState.Controller)
		{
			dialState.Controller = winrt::RadialController::CreateForCurrentView();
		}

		// Detach old event handlers using stored tokens
		textBox.GotFocus(dialState.GotFocusToken);
		textBox.LostFocus(dialState.LostFocusToken);

		if (e.NewValue())
		{
			dialState.GotFocusToken = textBox.GotFocus(&TextBoxExtensions::TextBox_GotFocus_SurfaceDial);
			dialState.LostFocusToken = textBox.LostFocus(&TextBoxExtensions::TextBox_LostFocus_SurfaceDial);
		}
	}

	void TextBoxExtensions::TextBox_GotFocus_SurfaceDial(winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
	    auto& dialState = DialState();
		dialState.TextBox = sender.try_as<winrt::TextBox>();

		const auto textBox = dialState.TextBox.get();
		if (!textBox || !dialState.Controller)
		{
			return;
		}

		if (!IsSurfaceDialOptionsSupported())
		{
			return;
		}

		// Detach previous controller handlers using stored tokens
		dialState.Controller.RotationChanged(dialState.RotationToken);
		dialState.Controller.ButtonClicked(dialState.ButtonToken);

		auto options = GetSurfaceDialOptions(textBox);
		if (!options)
		{
			options = SurfaceDialOptions::Default();
		}

		if (!dialState.StepTextMenuItem)
		{
			dialState.StepTextMenuItem = winrt::RadialControllerMenuItem::CreateFromKnownIcon(L"Step Text Box", options.Icon());
		}

		const auto menu = dialState.Controller.Menu();
		menu.Items().Append(dialState.StepTextMenuItem);
		menu.SelectMenuItem(dialState.StepTextMenuItem);

		dialState.Controller.UseAutomaticHapticFeedback(options.EnableHapticFeedback());
		dialState.Controller.RotationResolutionInDegrees(options.RotationResolutionInDegrees());
		dialState.RotationToken = dialState.Controller.RotationChanged(&TextBoxExtensions::Controller_RotationChanged);

		if (options.EnableTapToNextControl())
		{
			dialState.ButtonToken = dialState.Controller.ButtonClicked(&TextBoxExtensions::Controller_ButtonClicked);
		}
	}

	void TextBoxExtensions::TextBox_LostFocus_SurfaceDial([[maybe_unused]] winrt::IInspectable const& sender, [[maybe_unused]] winrt::RoutedEventArgs const& e)
	{
	    auto& dialState = DialState();
		const auto textBox = dialState.TextBox.get();
		if (!textBox || !dialState.Controller)
		{
			return;
		}

		auto options = GetSurfaceDialOptions(textBox);
		if (!options)
		{
			options = SurfaceDialOptions::Default();
		}

		if (dialState.StepTextMenuItem)
		{
			uint32_t index;
			if (const auto items = dialState.Controller.Menu().Items(); items.IndexOf(dialState.StepTextMenuItem, index))
			{
				items.RemoveAt(index);
			}
		}

		dialState.Controller.RotationChanged(dialState.RotationToken);

		if (options.EnableTapToNextControl())
		{
			dialState.Controller.ButtonClicked(dialState.ButtonToken);
		}

		dialState.TextBox = nullptr;
	}

	void TextBoxExtensions::Controller_RotationChanged([[maybe_unused]] winrt::RadialController const& sender, winrt::RadialControllerRotationChangedEventArgs const& args)
	{
	    const auto& dialState = DialState();
		const auto textBox = dialState.TextBox.get();
		if (!textBox)
		{
			return;
		}

		std::wstring text{ textBox.Text() };
		auto options = GetSurfaceDialOptions(textBox);
		if (!options)
		{
			options = SurfaceDialOptions::Default();
		}

		double number;
		try
		{
			number = std::stod(text);
			// We only care about the sign of RotationDeltaInDegrees to determine if we're going up/down
			// The value is controlled by the StepValue independent of when we should call the rotation changed event.
			number += (args.RotationDeltaInDegrees() > 0 ? 1.0 : -1.0) * options.StepValue();

			if (options.EnableMinMaxValue())
			{
				number = std::clamp(number, options.MinValue(), options.MaxValue());
			}
		}
		catch (...)
		{
			number = 0.0;
		}

		textBox.Text(winrt::format(L"{:.2f}", number));
	}

	void TextBoxExtensions::Controller_ButtonClicked([[maybe_unused]] winrt::RadialController const& sender, [[maybe_unused]] winrt::RadialControllerButtonClickedEventArgs const& args)
	{
		winrt::FocusManager::TryMoveFocus(winrt::FocusNavigationDirection::Next);
	}
}
