#include "pch.h"
#include "winrt_module_imports.h"
#include "../Triggers/NetworkConnectionStateTrigger.h"

namespace winrt::XamlToolkit::WinUI::implementation
{
	void NetworkConnectionStateTrigger::EnsureProperties()
	{
		if (!ConnectionStateProperty)
		{
			ConnectionStateProperty = winrt::DependencyProperty::Register(
				L"ConnectionState",
				winrt::xaml_typename<winrt::XamlToolkit::WinUI::ConnectionState>(),
				winrt::xaml_typename<class_type>(),
				winrt::PropertyMetadata(winrt::box_value(winrt::XamlToolkit::WinUI::ConnectionState::Connected), &NetworkConnectionStateTrigger::OnConnectionStatePropertyChanged));
		}
	}
}
