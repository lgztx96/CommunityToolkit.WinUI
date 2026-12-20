#pragma once


#include "NetworkConnectionStateTrigger.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>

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
	struct NetworkConnectionStateTrigger : ReferenceTracker<NetworkConnectionStateTrigger, NetworkConnectionStateTriggerT>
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
