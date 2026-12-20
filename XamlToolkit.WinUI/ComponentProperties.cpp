#include "pch.h"
#include "winrt_module_imports.h"
#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <mutex>
#endif
#include <xtk/ComponentProperties.h>

#include "Extensions/Element/FrameworkElementExtensions.h"
#include "Extensions/Element/UIElementExtensions.h"
#include "Extensions/ListViewBase/ListViewExtensions.h"
#include "Extensions/Media/VisualExtensions.h"
#include "Extensions/ScrollViewer/ScrollViewerExtensions.h"
#include "Extensions/Shadows/AttachedDropShadow.h"
#include "Extensions/Shadows/AttachedShadowBase.h"
#include "Extensions/Shadows/Effects.h"
#include "Extensions/Text/HyperlinkExtensions.h"
#include "Extensions/Text/TextBoxExtensions.h"
#include "Triggers/ControlSizeTrigger.h"
#include "Triggers/IsEqualStateTrigger.h"
#include "Triggers/IsNotEqualStateTrigger.h"
#include "Triggers/IsNullOrEmptyStateTrigger.h"
#include "Triggers/NetworkConnectionStateTrigger.h"
#include "Triggers/RegexStateTrigger.h"
#include "Triggers/UserHandPreferenceStateTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void EnsureProperties()
	{
		static std::once_flag once;
		std::call_once(once, []
		{
			::winrt::XamlToolkit::WinUI::implementation::FrameworkElementExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::UIElementExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::ListViewExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::VisualExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::ScrollViewerExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::AttachedDropShadow::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::AttachedShadowBase::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::Effects::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::HyperlinkExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::TextBoxExtensions::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::ControlSizeTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::IsEqualStateTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::IsNotEqualStateTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::IsNullOrEmptyStateTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::NetworkConnectionStateTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::RegexStateTrigger::EnsureProperties();
			::winrt::XamlToolkit::WinUI::implementation::UserHandPreferenceStateTrigger::EnsureProperties();
		});
	}
}
