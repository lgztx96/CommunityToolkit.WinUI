#pragma once

#if defined(__INTELLISENSE__) || !defined(USE_WINRT_MODULES)
#include <unknwn.h>

// Include headers directly for IntelliSense type resolution
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Composition.Interactions.h>

#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>

#include <winrt/XamlToolkit.WinUI.h>

#include <winrt/Microsoft.UI.Composition.Interactions.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <wil/cppwinrt.h>
#include <wil/cppwinrt_helpers.h>
#include <wil/cppwinrt_authoring.h>
#include <wil/resource.h>
#else
import std;
#define WINRT_IMPORT_MODULE
// WinRT namespace modules
import winrt.Windows.Foundation;
import winrt.Windows.Foundation.Collections;
import winrt.Windows.Foundation.Numerics;
import winrt.Windows.UI;
import winrt.Windows.UI.Xaml.Interop;
import winrt.Windows.UI.Composition.Interactions;

import winrt.Microsoft.UI.Composition;
import winrt.Microsoft.UI.Xaml;
import winrt.Microsoft.UI.Xaml.Hosting;
import winrt.Microsoft.UI.Xaml.Media.Animation;

import winrt.XamlToolkit.WinUI;

import winrt.Microsoft.UI.Composition.Interactions;
import winrt.Microsoft.UI.Dispatching;
#endif

#include <wil_cppwinrt_module.h>
