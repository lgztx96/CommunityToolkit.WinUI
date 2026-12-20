#include "pch.h"
#include <xtk/GlobalDependencyProperty.h>
#include "winrt_module_imports.h"
#include <xtk/XamlShutdown.h>
#include "TextBoxExtensions.h"
#if __has_include("TextBoxExtensions.g.cpp")
#include "TextBoxExtensions.g.cpp"
#endif

namespace winrt::XamlToolkit::WinUI::implementation
{
	TextBoxExtensions::SurfaceDialState& TextBoxExtensions::DialState()
	{
		thread_local SurfaceDialState state;
		[[maybe_unused]] thread_local const bool registered =
			xtk::RegisterXamlShutdownCleanup(&TextBoxExtensions::CleanupSurfaceDialState, &state);
		return state;
	}

	void TextBoxExtensions::CleanupSurfaceDialState(void* context) noexcept
	{
		auto& state = *static_cast<SurfaceDialState*>(context);
		state.TextBox = nullptr;
		state.StepTextMenuItem = nullptr;
		state.Controller = nullptr;
		state.GotFocusToken = {};
		state.LostFocusToken = {};
		state.RotationToken = {};
		state.ButtonToken = {};
	}

#pragma region SurfaceDial - Dependency Property Registration

	GlobalDependencyProperty TextBoxExtensions::SurfaceDialOptionsProperty{ nullptr };

#pragma endregion

#pragma region SurfaceDial - Getters and Setters

	winrt::XamlToolkit::WinUI::SurfaceDialOptions TextBoxExtensions::GetSurfaceDialOptions(winrt::TextBox const& obj)
	{
		return obj.GetValue(SurfaceDialOptionsProperty()).try_as<winrt::XamlToolkit::WinUI::SurfaceDialOptions>();
	}

	void TextBoxExtensions::SetSurfaceDialOptions(winrt::TextBox const& obj, winrt::XamlToolkit::WinUI::SurfaceDialOptions const& value)
	{
		obj.SetValue(SurfaceDialOptionsProperty(), value);
	}

	bool TextBoxExtensions::IsSurfaceDialOptionsSupported()
	{
		return winrt::RadialController::IsSupported();
	}

	winrt::RadialController TextBoxExtensions::Controller()
	{
	    auto& dialState = DialState();
		if (!dialState.Controller)
		{
			dialState.Controller = winrt::RadialController::CreateForCurrentView();
		}
		return dialState.Controller;
	}

	void TextBoxExtensions::Controller(winrt::RadialController const& value)
	{
		DialState().Controller = value;
	}

#pragma endregion
}
