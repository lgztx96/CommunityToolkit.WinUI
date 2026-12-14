set(MODULEBUILDER_SRC "${TOOLKIT_ROOT}/XamlToolkit.WinUI.ModuleBuilder")
set(MODULEBUILDER_MODULE_INCLUDE "Microsoft.Graphics;Microsoft.UI;Microsoft.Web;Microsoft.Windows;Windows.ApplicationModel;Windows.Data;Windows.Devices;Windows.Foundation;Windows.Globalization;Windows.Graphics;Windows.Media;Windows.Networking;Windows.Perception;Windows.Security;Windows.Storage;Windows.System;Windows.UI;Windows.UI.Xaml.Interop;Windows.Web")
set(MODULEBUILDER_MODULE_EXCLUDE "Windows.UI.Xaml;Windows.Gaming;Windows.AI;Windows.Graphics.Holographic;Windows.Graphics.Printing3D;Windows.Services.Cortana;Windows.Services.Maps;Windows.Networking.Vpn;Windows.Networking.Proximity;Windows.Networking.NetworkOperators;Windows.ApplicationModel.Store.Preview;Windows.ApplicationModel.UserActivities;Windows.ApplicationModel.Holographic;Windows.UI.Input.Preview;Windows.ApplicationModel.ConversationalAgent;Windows.ApplicationModel.Preview")
toolkit_package_winmds(TOOLKIT_WINMDS)
toolkit_include_directories(TOOLKIT_INCLUDES)

if(TOOLKIT_HEADER_ONLY)
    add_library(XamlToolkit.WinUI.ModuleBuilder INTERFACE)
    toolkit_cppwinrt_modules(XamlToolkit.WinUI.ModuleBuilder
        HEADER_ONLY
        OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/Generated Files"
        INPUT_WINMDS ${TOOLKIT_WINMDS})
    return()
endif()

add_library(XamlToolkit.WinUI.ModuleBuilder STATIC
    "${MODULEBUILDER_SRC}/pch.cpp")

toolkit_cppwinrt_modules(XamlToolkit.WinUI.ModuleBuilder
    OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/Generated Files"
    INPUT_WINMDS ${TOOLKIT_WINMDS}
    MODULE_INCLUDE ${MODULEBUILDER_MODULE_INCLUDE}
    MODULE_EXCLUDE ${MODULEBUILDER_MODULE_EXCLUDE})

toolkit_apply_common_settings(XamlToolkit.WinUI.ModuleBuilder)
target_compile_definitions(XamlToolkit.WinUI.ModuleBuilder PRIVATE
    WIN32_LEAN_AND_MEAN
    WINRT_LEAN_AND_MEAN)
target_include_directories(XamlToolkit.WinUI.ModuleBuilder PRIVATE
    "${MODULEBUILDER_SRC}"
    ${TOOLKIT_INCLUDES})
set_target_properties(XamlToolkit.WinUI.ModuleBuilder PROPERTIES
    OUTPUT_NAME "XamlToolkit.WinUI.ModuleBuilder")