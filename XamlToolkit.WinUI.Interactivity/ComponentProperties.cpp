#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "Core/ChangeCustomPropertyAction.h"
#include "Core/ChangeDependencyPropertyAction.h"
#include "Core/Triggers/DataTriggerBehavior.h"
#include "Core/Triggers/EventTriggerBehavior.h"
#include "Core/GoToStateAction.h"
#include "Core/IncrementalUpdateBehavior.h"
#include "Core/InvokeCommandAction.h"
#include "Core/NavigateToPageAction.h"
#include "Interaction.h"
#include "Media/ControlStoryboardAction.h"
#include "Media/PlaySoundAction.h"
#include "Trigger.h"

namespace winrt::XamlToolkit::WinUI::Interactivity::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::ChangeCustomPropertyAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::ChangeDependencyPropertyAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::DataTriggerBehavior::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::EventTriggerBehavior::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::GoToStateAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::IncrementalUpdateBehavior::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::InvokeCommandAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::NavigateToPageAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::Interaction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::ControlStoryboardAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::PlaySoundAction::EnsureProperties();
			::winrt::XamlToolkit::WinUI::Interactivity::implementation::Trigger::EnsureProperties();
		});
	}
}
