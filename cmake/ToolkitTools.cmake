set(TOOLKIT_CPPWINRT_EXE "${TOOLKIT_CPPWINRT_DIR}/bin/cppwinrt.exe")
set(TOOLKIT_WINMDGEN_EXE "${CMAKE_CURRENT_LIST_DIR}/tools/winmdgen/winmdgen.exe")
set(TOOLKIT_XAML_COMPILER "${CMAKE_CURRENT_LIST_DIR}/tools/xamlcompiler/net472/XamlCompiler.exe")
set(TOOLKIT_GENXBF_DIR "${CMAKE_CURRENT_LIST_DIR}/tools/xamlcompiler/")
set(TOOLKIT_MAKEPRI_EXE "${CMAKE_CURRENT_LIST_DIR}/tools/makepri/makepri.exe")

foreach(_required
        "${TOOLKIT_CPPWINRT_EXE}"
        "${TOOLKIT_WINMDGEN_EXE}"
        "${TOOLKIT_XAML_COMPILER}"
        "${TOOLKIT_MAKEPRI_EXE}")
    if(NOT EXISTS "${_required}")
        message(FATAL_ERROR "Required tool not found: ${_required}")
    endif()
endforeach()