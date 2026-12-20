#pragma once

#include "CameraPreview.g.h"
#include <xtk/ComponentProperties.h>
#include <xtk/GlobalDependencyProperty.h>
#include <xtk/ReferenceTracker.h>
#include <xtk/event.h>

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Capture.Frames.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/XamlToolkit.WinUI.Helpers.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <string_view>
#endif

namespace winrt
{
	using namespace ::winrt::Windows::Foundation;
	using namespace ::winrt::Windows::Foundation::Collections;
	using namespace ::winrt::Windows::Media::Capture::Frames;
	using namespace ::winrt::Windows::Media::Core;
	using namespace ::winrt::Windows::Media::Playback;
	using namespace ::winrt::Microsoft::UI::Xaml;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls;
	using namespace ::winrt::Microsoft::UI::Xaml::Controls::Primitives;
	using namespace ::winrt::XamlToolkit::WinUI::Helpers;
}

namespace winrt::XamlToolkit::WinUI::Controls::implementation
{
	struct CameraPreview : ReferenceTracker<CameraPreview, CameraPreviewT>
	{
	private:
		static constexpr std::wstring_view Preview_MediaPlayerElementControl = L"MediaPlayerElementControl";
		static constexpr std::wstring_view Preview_FrameSourceGroupButton = L"FrameSourceGroupButton";

		winrt::MediaPlayer _mediaPlayer{ nullptr };
		winrt::MediaPlayerElement _mediaPlayerElementControl{ nullptr };
		tracker_ref<winrt::Button> _frameSourceGroupButton{ this };
		winrt::IVectorView<winrt::MediaFrameSourceGroup> _frameSourceGroups{ nullptr };

		winrt::event_token _frameSourceGroupButtonClickToken;

		bool IsFrameSourceGroupButtonAvailable() const { return _frameSourceGroups && _frameSourceGroups.Size() > 1; }

		static void IsFrameSourceGroupButtonVisibleChanged(winrt::DependencyObject const& d, winrt::DependencyPropertyChangedEventArgs const& e);

	public:

		static void EnsureProperties();

		static inline GlobalDependencyProperty IsFrameSourceGroupButtonVisibleProperty;

		bool IsFrameSourceGroupButtonVisible() const
		{
			return winrt::unbox_value<bool>(GetValue(IsFrameSourceGroupButtonVisibleProperty()));
		}

		void IsFrameSourceGroupButtonVisible(bool value)
		{
			SetValue(IsFrameSourceGroupButtonVisibleProperty(), winrt::box_value(value));
		}

		wil::single_threaded_rw_property<winrt::CameraHelper> CameraHelper{ nullptr };

		xtk::untyped_event<PreviewFailedEventArgs> PreviewFailed{ this };

		winrt::IAsyncAction StartAsync();

		winrt::IAsyncAction StartAsync(winrt::CameraHelper const& cameraHelper);

		void Stop();

		CameraPreview();

		~CameraPreview();

		winrt::fire_and_forget OnApplyTemplate();

	private:
		winrt::IAsyncAction InitializeAsync();

		winrt::IAsyncAction FrameSourceGroupButton_ClickAsync(winrt::IInspectable const& sender, winrt::RoutedEventArgs const& e);

		void InvokePreviewFailed(winrt::hstring const& error);

		void SetMediaPlayerSource();

		void SetUIControls(CameraHelperResult result);

		void SetFrameSourceGroupButtonVisibility();
	};
}

namespace winrt::XamlToolkit::WinUI::Controls::factory_implementation
{
	struct CameraPreview : CameraPreviewT<CameraPreview, implementation::CameraPreview>
	{
		CameraPreview()
		{
			::winrt::XamlToolkit::WinUI::Controls::implementation::EnsureProperties();
		}
	};
}
