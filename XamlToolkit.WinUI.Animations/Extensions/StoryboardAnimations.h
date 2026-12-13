#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#else
import winrt.Windows.Foundation;
import winrt.Microsoft.UI.Xaml.Media;
#endif

namespace winrt::XamlToolkit::WinUI::Animations
{
	/// <summary>
	/// An extension class for the <see cref="Storyboard"/> type.
	/// </summary>
	class StoryboardAnimations
	{
	public:
		/// <summary>
		/// Starts an animation and returns an async action that reports when it completes.
		/// </summary>
		/// <param name="storyboard">The target storyboard to start.</param>
		/// <returns>An <see cref="IAsyncAction"/> that completes when <paramref name="storyboard"/> completes.</returns>
		static winrt::Windows::Foundation::IAsyncAction BeginAsync(
			winrt::Microsoft::UI::Xaml::Media::Animation::Storyboard storyboard);
	};
}
