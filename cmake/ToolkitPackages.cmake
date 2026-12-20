if(NOT DEFINED TOOLKIT_ROOT)
    message(FATAL_ERROR "ToolkitPackages.cmake: TOOLKIT_ROOT is not set")
endif()

include("${CMAKE_CURRENT_LIST_DIR}/Packages.cmake")

# NuGet root precedence: explicit override, NUGET_PACKAGES, nuget.config
# globalPackagesFolder (relative to the repo), per-user global cache.
if(NOT DEFINED TOOLKIT_NUGET_ROOT OR TOOLKIT_NUGET_ROOT STREQUAL "")
    if(DEFINED ENV{NUGET_PACKAGES} AND NOT "$ENV{NUGET_PACKAGES}" STREQUAL "")
        file(TO_CMAKE_PATH "$ENV{NUGET_PACKAGES}" TOOLKIT_NUGET_ROOT)
    else()
        set(_toolkit_nuget_config "${TOOLKIT_ROOT}/nuget.config")
        if(EXISTS "${_toolkit_nuget_config}")
            file(READ "${_toolkit_nuget_config}" _toolkit_nuget_xml)
            string(REGEX MATCH
                "<add[ \t\r\n]+key=\"globalPackagesFolder\"[ \t\r\n]+value=\"([^\"]+)\""
                _toolkit_global_folder "${_toolkit_nuget_xml}")
            if(CMAKE_MATCH_1)
                set(_toolkit_global_folder "${CMAKE_MATCH_1}")
                if(NOT IS_ABSOLUTE "${_toolkit_global_folder}")
                    get_filename_component(_toolkit_global_folder
                        "${_toolkit_global_folder}" ABSOLUTE
                        BASE_DIR "${TOOLKIT_ROOT}")
                endif()
                file(TO_CMAKE_PATH "${_toolkit_global_folder}" TOOLKIT_NUGET_ROOT)
            endif()
        endif()
        if(NOT DEFINED TOOLKIT_NUGET_ROOT OR TOOLKIT_NUGET_ROOT STREQUAL "")
            file(TO_CMAKE_PATH "$ENV{USERPROFILE}/.nuget/packages" TOOLKIT_NUGET_ROOT)
        endif()
    endif()
endif()

message(STATUS "NuGet package root: ${TOOLKIT_NUGET_ROOT}")

function(toolkit_package_version out_var package)
    string(MAKE_C_IDENTIFIER "${package}" _key)
    get_property(_version GLOBAL PROPERTY "TOOLKIT_PACKAGE_VERSION_${_key}")
    if(NOT _version)
        message(FATAL_ERROR "Package version not registered in cmake/Packages.cmake: ${package}")
    endif()
    set(${out_var} "${_version}" PARENT_SCOPE)
endfunction()

function(toolkit_package_dir out_var package)
    toolkit_package_version(_version "${package}")
    string(TOLOWER "${package}" _lower)
    set(_dir "${TOOLKIT_NUGET_ROOT}/${_lower}/${_version}")
    if(NOT EXISTS "${_dir}")
        message(FATAL_ERROR
            "NuGet package folder not found: ${_dir}\n"
            "Restore the package with your NuGet client before configuring CMake.")
    endif()
    set(${out_var} "${_dir}" PARENT_SCOPE)
endfunction()

if(DEFINED ENV{TOOLKIT_CPPWINRT_DIR} AND NOT "$ENV{TOOLKIT_CPPWINRT_DIR}" STREQUAL "")
    set(TOOLKIT_CPPWINRT_DIR "$ENV{TOOLKIT_CPPWINRT_DIR}")
    if(NOT EXISTS "${TOOLKIT_CPPWINRT_DIR}/bin/cppwinrt.exe")
        message(FATAL_ERROR
            "TOOLKIT_CPPWINRT_DIR does not contain bin/cppwinrt.exe: ${TOOLKIT_CPPWINRT_DIR}")
    endif()
else()
    toolkit_package_dir(TOOLKIT_CPPWINRT_DIR "YexuanXiao.CppWinRTPlus")
endif()
toolkit_package_dir(TOOLKIT_WINUI_DIR "Microsoft.WindowsAppSDK.WinUI")
toolkit_package_dir(TOOLKIT_FOUNDATION_DIR "Microsoft.WindowsAppSDK.Foundation")
toolkit_package_dir(TOOLKIT_INTERACTIVE_DIR "Microsoft.WindowsAppSDK.InteractiveExperiences")
toolkit_package_dir(TOOLKIT_BASE_DIR "Microsoft.WindowsAppSDK.Base")
toolkit_package_dir(TOOLKIT_BUILDTOOLS_DIR "Microsoft.Windows.SDK.BuildTools")
toolkit_package_dir(TOOLKIT_MSIX_DIR "Microsoft.Windows.SDK.BuildTools.MSIX")
toolkit_package_dir(TOOLKIT_WIN2D_DIR "Microsoft.Graphics.Win2D")
toolkit_package_dir(TOOLKIT_WEBVIEW2_DIR "Microsoft.Web.WebView2")

string(TOUPPER "${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}" _toolkit_arch_hint)
if(NOT _toolkit_arch_hint)
    string(TOUPPER "${CMAKE_GENERATOR_PLATFORM}" _toolkit_arch_hint)
endif()
if(NOT _toolkit_arch_hint)
    string(TOUPPER "${CMAKE_CXX_COMPILER_TARGET}" _toolkit_arch_hint)
endif()
if(NOT _toolkit_arch_hint)
    string(TOUPPER "${CMAKE_SYSTEM_PROCESSOR}" _toolkit_arch_hint)
endif()

if(_toolkit_arch_hint MATCHES "ARM64EC")
    set(TOOLKIT_ARCH "arm64ec")
elseif(_toolkit_arch_hint MATCHES "ARM64|AARCH64")
    set(TOOLKIT_ARCH "arm64")
elseif(_toolkit_arch_hint MATCHES "^(X86|I[3-6]86|WIN32)$")
    set(TOOLKIT_ARCH "x86")
elseif(_toolkit_arch_hint MATCHES "X86_64|AMD64|X64")
    set(TOOLKIT_ARCH "x64")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(TOOLKIT_ARCH "x64")
else()
    set(TOOLKIT_ARCH "x86")
endif()

if(TOOLKIT_ARCH STREQUAL "x86")
    set(TOOLKIT_WINAPPSDK_ARCH "x86")
    set(TOOLKIT_CPPWINRT_ARCH "win32")
elseif(TOOLKIT_ARCH STREQUAL "x64")
    set(TOOLKIT_WINAPPSDK_ARCH "x64")
    set(TOOLKIT_CPPWINRT_ARCH "x64")
elseif(TOOLKIT_ARCH STREQUAL "arm64")
    set(TOOLKIT_WINAPPSDK_ARCH "arm64")
    set(TOOLKIT_CPPWINRT_ARCH "arm64")
else()
    set(TOOLKIT_WINAPPSDK_ARCH "arm64ec")
    set(TOOLKIT_CPPWINRT_ARCH "x64")
endif()

set(TOOLKIT_INTERACTIVE_ARCH "win10-${TOOLKIT_WINAPPSDK_ARCH}")
if(TOOLKIT_ARCH STREQUAL "arm64ec")
    set(TOOLKIT_WIN2D_ARCH "arm64")
    set(TOOLKIT_WEBVIEW2_ARCH "arm64")
else()
    set(TOOLKIT_WIN2D_ARCH "${TOOLKIT_ARCH}")
    set(TOOLKIT_WEBVIEW2_ARCH "${TOOLKIT_ARCH}")
endif()

set(TOOLKIT_FOUNDATION_LIB_DIR
    "${TOOLKIT_FOUNDATION_DIR}/lib/native/${TOOLKIT_WINAPPSDK_ARCH}")
set(TOOLKIT_INTERACTIVE_LIB_DIR
    "${TOOLKIT_INTERACTIVE_DIR}/lib/native/${TOOLKIT_INTERACTIVE_ARCH}")
set(TOOLKIT_WIN2D_ARCH_INCLUDE_DIR
    "${TOOLKIT_WIN2D_DIR}/include/${TOOLKIT_WIN2D_ARCH}")
set(TOOLKIT_CPPWINRT_FAST_FORWARDER_LIB
    "${TOOLKIT_CPPWINRT_DIR}/build/native/lib/${TOOLKIT_CPPWINRT_ARCH}/cppwinrt_fast_forwarder.lib")
set(TOOLKIT_WEBVIEW2_LIB_DIR
    "${TOOLKIT_WEBVIEW2_DIR}/build/native/${TOOLKIT_WEBVIEW2_ARCH}")

foreach(_toolkit_arch_path IN ITEMS
        "${TOOLKIT_FOUNDATION_LIB_DIR}"
        "${TOOLKIT_INTERACTIVE_LIB_DIR}"
        "${TOOLKIT_WIN2D_ARCH_INCLUDE_DIR}"
        "${TOOLKIT_WEBVIEW2_LIB_DIR}")
    if(NOT EXISTS "${_toolkit_arch_path}")
        message(FATAL_ERROR
            "Package does not provide ${TOOLKIT_ARCH} binaries: ${_toolkit_arch_path}")
    endif()
endforeach()

if(DEFINED ENV{WindowsSdkDir} AND NOT "$ENV{WindowsSdkDir}" STREQUAL "")
    file(TO_CMAKE_PATH "$ENV{WindowsSdkDir}" _toolkit_sdk_root)
    string(REGEX REPLACE "/+$" "" _toolkit_sdk_root "${_toolkit_sdk_root}")
else()
    set(_toolkit_sdk_root "C:/Program Files (x86)/Windows Kits/10")
endif()
file(GLOB _sdk_bin_dirs "${_toolkit_sdk_root}/bin/10.*")
set(_sdk_bin_valid "")
foreach(_sdk_bin IN LISTS _sdk_bin_dirs)
    get_filename_component(_sdk_candidate "${_sdk_bin}" NAME)
    if(EXISTS "${_toolkit_sdk_root}/References/${_sdk_candidate}")
        list(APPEND _sdk_bin_valid "${_sdk_bin}")
    endif()
endforeach()
if(NOT _sdk_bin_valid)
    message(FATAL_ERROR
        "Windows SDK 10 with reference metadata not found under ${_toolkit_sdk_root}")
endif()
list(SORT _sdk_bin_valid)
list(GET _sdk_bin_valid -1 _sdk_bin_latest)
get_filename_component(TOOLKIT_SDK_VERSION "${_sdk_bin_latest}" NAME)
set(TOOLKIT_SDK_ROOT "${_toolkit_sdk_root}")
set(TOOLKIT_SDK_REFERENCES "${TOOLKIT_SDK_ROOT}/References/${TOOLKIT_SDK_VERSION}")
set(TOOLKIT_SDK_UNION_WINMD
    "${TOOLKIT_SDK_ROOT}/UnionMetadata/${TOOLKIT_SDK_VERSION}/Windows.winmd")
set(TOOLKIT_SDK_FACADE_WINMD
    "${TOOLKIT_SDK_ROOT}/UnionMetadata/${TOOLKIT_SDK_VERSION}/Facade/windows.winmd")
if(NOT EXISTS "${TOOLKIT_SDK_UNION_WINMD}")
    message(WARNING "Windows union metadata not found: ${TOOLKIT_SDK_UNION_WINMD}")
endif()

function(toolkit_sdk_winmds out_var)
    set(_platform_xml "${TOOLKIT_SDK_ROOT}/Platforms/UAP/${TOOLKIT_SDK_VERSION}/Platform.xml")
    if(NOT EXISTS "${_platform_xml}")
        message(FATAL_ERROR "UAP Platform.xml not found: ${_platform_xml}")
    endif()
    file(READ "${_platform_xml}" _platform_text)
    string(REGEX MATCHALL "<ApiContract name=\"([^\"]+)\" version=\"([^\"]+)\"/>" _contracts "${_platform_text}")
    set(_winmds "")
    foreach(_contract IN LISTS _contracts)
        string(REGEX MATCH "name=\"([^\"]+)\" version=\"([^\"]+)\"" _m "${_contract}")
        set(_name "${CMAKE_MATCH_1}")
        set(_version "${CMAKE_MATCH_2}")
        list(APPEND _winmds "${TOOLKIT_SDK_REFERENCES}/${_name}/${_version}/${_name}.winmd")
    endforeach()
    set(${out_var} "${_winmds}" PARENT_SCOPE)
endfunction()

function(toolkit_package_winmds out_var)
    toolkit_sdk_winmds(_sdk_winmds)
    file(GLOB _foundation "${TOOLKIT_FOUNDATION_DIR}/metadata/*.winmd")
    file(GLOB _interactive_versions "${TOOLKIT_INTERACTIVE_DIR}/metadata/10.*")
    list(SORT _interactive_versions)
    list(GET _interactive_versions -1 _interactive_version)
    file(GLOB _interactive "${_interactive_version}/*.winmd")
    file(GLOB _winui "${TOOLKIT_WINUI_DIR}/metadata/*.winmd")
    set(_win2d "${TOOLKIT_WIN2D_DIR}/lib/uap10.0/Microsoft.Graphics.Canvas.winmd")
    set(_webview2 "${TOOLKIT_WEBVIEW2_DIR}/lib/Microsoft.Web.WebView2.Core.winmd")

    set(_all ${_sdk_winmds} ${_foundation} ${_interactive} ${_winui})
    if(EXISTS "${_win2d}")
        list(APPEND _all "${_win2d}")
    endif()
    if(EXISTS "${_webview2}")
        list(APPEND _all "${_webview2}")
    endif()
    list(REMOVE_DUPLICATES _all)
    set(${out_var} "${_all}" PARENT_SCOPE)
endfunction()

# XAML compiler references: SDK contract winmds plus the Windows facade.
function(toolkit_xaml_reference_winmds out_var)
    toolkit_package_winmds(_all)
    if(EXISTS "${TOOLKIT_SDK_FACADE_WINMD}")
        list(APPEND _all "${TOOLKIT_SDK_FACADE_WINMD}")
    endif()
    list(REMOVE_DUPLICATES _all)
    set(${out_var} "${_all}" PARENT_SCOPE)
endfunction()

function(toolkit_include_directories out_var)
    set(_dirs
        "${TOOLKIT_ROOT}/wil/include"
        "${TOOLKIT_FOUNDATION_DIR}/include"
        "${TOOLKIT_INTERACTIVE_DIR}/include"
        "${TOOLKIT_WINUI_DIR}/include"
        "${TOOLKIT_WIN2D_DIR}/include"
        "${TOOLKIT_WIN2D_ARCH_INCLUDE_DIR}"
        "${TOOLKIT_WEBVIEW2_DIR}/build/native/include"
        "${TOOLKIT_WEBVIEW2_DIR}/build/native/include-winrt")
    set(${out_var} "${_dirs}" PARENT_SCOPE)
endfunction()