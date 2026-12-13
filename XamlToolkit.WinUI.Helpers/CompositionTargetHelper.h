#pragma once

#include "CompositionTargetHelper.g.h"

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#endif

namespace winrt::XamlToolkit::WinUI::Helpers::implementation
{
	struct CompositionTargetHelper
	{
		CompositionTargetHelper() = delete;

		static winrt::Windows::Foundation::IAsyncOperation<bool>
		ExecuteAfterCompositionRenderingAsync(CompositionRenderingCallback callback);
	};
}

namespace winrt::XamlToolkit::WinUI::Helpers::factory_implementation
{
	struct CompositionTargetHelper : CompositionTargetHelperT<CompositionTargetHelper, implementation::CompositionTargetHelper>
	{
	};
}