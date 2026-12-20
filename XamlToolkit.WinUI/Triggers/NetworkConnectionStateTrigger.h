#pragma once


#include "NetworkConnectionStateTrigger.g.h"
#include <microsoft.ui.xaml.hosting.referencetracker.h>

#if defined(__MINGW32__)
#ifndef XTK_REFERENCE_TRACKER_EXTENSION_UUID
#define XTK_REFERENCE_TRACKER_EXTENSION_UUID
__CRT_UUID_DECL(IReferenceTrackerExtension,
	0x4e897caa, 0x59d5, 0x4613, 0x8f, 0x8c, 0xf7, 0xeb, 0xd1, 0xf3, 0x99, 0xb0)
#endif
#endif
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Dispatching;
	using namespace ::winrt::Windows::Networking::Connectivity;
}

namespace winrt::XamlToolkit::WinUI::implementation
{
	struct NetworkConnectionStateTrigger : NetworkConnectionStateTriggerT<NetworkConnectionStateTrigger, ::IReferenceTrackerExtension>
	{
		NetworkConnectionStateTrigger();
		~NetworkConnectionStateTrigger();

		static void EnsureProperties();

		winrt::XamlToolkit::WinUI::ConnectionState ConnectionState() const { return winrt::unbox_value<winrt::XamlToolkit::WinUI::ConnectionState>(GetValue(ConnectionStateProperty())); }
		void ConnectionState(winrt::XamlToolkit::WinUI::ConnectionState const& value) const { SetValue(ConnectionStateProperty(), winrt::box_value(value)); }

		static GlobalDependencyProperty ConnectionStateProperty;

	private:
		static void OnConnectionStatePropertyChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

		void UpdateState();

		void OnNetworkStatusChanged(winrt::IInspectable const& sender);

		winrt::event_token _networkStatusChangedToken;
	};
}

namespace winrt::XamlToolkit::WinUI::factory_implementation
{
	struct NetworkConnectionStateTrigger : NetworkConnectionStateTriggerT<NetworkConnectionStateTrigger, implementation::NetworkConnectionStateTrigger>
	{
		NetworkConnectionStateTrigger()
		{
			::winrt::XamlToolkit::WinUI::implementation::EnsureProperties();
		}
	};
}
