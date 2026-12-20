#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#else
import winrt.Windows.Foundation;
import winrt.Microsoft.UI.Xaml.Hosting;
#endif

namespace xtk
{
	// Registers a synchronous cleanup callback with the current thread's XAML runtime.
	// The callback runs on the owning UI thread after XAML has unloaded its objects and
	// before the DispatcherQueue finishes shutting down. Returns false when XAML is not
	// active on the calling thread; callers may retry from a UI thread later.
	inline bool RegisterXamlShutdownCleanup(void (*callback)(void*), void* context) noexcept
	{
		if (!callback)
		{
			return false;
		}

		try
		{
			using namespace winrt::Microsoft::UI::Xaml::Hosting;

			auto manager = WindowsXamlManager::GetForCurrentThread();
			if (!manager)
			{
				return false;
			}

			winrt::Windows::Foundation::TypedEventHandler<WindowsXamlManager, XamlShutdownCompletedOnThreadEventArgs> handler(
				[callback, context](WindowsXamlManager const&, XamlShutdownCompletedOnThreadEventArgs const&)
				{
					callback(context);
				});
			manager.XamlShutdownCompletedOnThread(handler);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}
}
