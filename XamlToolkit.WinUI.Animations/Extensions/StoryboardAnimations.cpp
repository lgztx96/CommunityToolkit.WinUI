#include "pch.h"
#include "StoryboardAnimations.h"
#include "winrt_module_imports.h"

namespace winrt::XamlToolkit::WinUI::Animations
{
    winrt::Windows::Foundation::IAsyncAction StoryboardAnimations::BeginAsync(
			winrt::Microsoft::UI::Xaml::Media::Animation::Storyboard storyboard)
		{
			wil::shared_event completionEvent(wil::EventOptions::ManualReset);
			winrt::event_token token = storyboard.Completed([=](auto&&...)
			{
				completionEvent.SetEvent();
			});

			storyboard.Begin();
			co_await winrt::resume_on_signal(completionEvent.get());
			co_await wil::resume_foreground(storyboard.DispatcherQueue());
			storyboard.Completed(token);
		}
}
