#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "Actions/NavigateToUriAction.h"
#include "Animations/InvokeActionsActivity.h"
#include "Animations/StartAnimationAction.h"
#include "Animations/StopAnimationAction.h"
#include "Focus/FocusBehavior.h"
#include "Focus/FocusTarget.h"
#include "Keyboard/KeyDownTriggerBehavior.h"
#include "Notification/Notification.h"
#include "Viewport/ViewportBehavior.h"

namespace winrt::XamlToolkit::WinUI::Behaviors::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::NavigateToUriAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::InvokeActionsActivity::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::StartAnimationAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::StopAnimationAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::FocusBehavior::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::FocusTarget::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::KeyDownTriggerBehavior::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::Notification::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Behaviors::implementation::ViewportBehavior::EnsureProperties();
		});
	}
}
