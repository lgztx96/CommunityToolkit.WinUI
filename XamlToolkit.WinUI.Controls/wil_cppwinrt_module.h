#pragma once

#pragma warning(push)
#pragma warning(disable : 4348)

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#else
import winrt.Windows.Foundation;
import winrt.Windows.Foundation.Collections;
import winrt.Windows.System;
import winrt.Windows.UI.Core;
import winrt.Microsoft.UI.Xaml.Data;
import winrt.Microsoft.UI.Dispatching;

#define WINRT_IMPORT_MODULE
#define WINRT_BASE_H
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#endif

#include <wil/cppwinrt.h>
#include <wil/cppwinrt_helpers.h>
#include <wil/wistd_type_traits.h>
#include <wil/cppwinrt_authoring.h>
#include <wil/resource.h>

#pragma warning(pop)
