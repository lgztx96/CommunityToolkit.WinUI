function(toolkit_apply_common_settings target)
    target_compile_features(${target} PUBLIC cxx_std_23)
    if(ARGC GREATER 1 AND ARGV1)
        target_precompile_headers(${target} PRIVATE "${ARGV1}")
        if(TOOLKIT_WINRT_HEADERS AND NOT TOOLKIT_MINGW)
            # Header-only builds also precompile the shared projection headers
            # (MinGW PCH stays under GCC's 2 GB limit).
            get_filename_component(_toolkit_pch_dir "${ARGV1}" DIRECTORY)
            if(EXISTS "${_toolkit_pch_dir}/winrt_module_imports.h")
                target_precompile_headers(${target} PRIVATE
                    "${_toolkit_pch_dir}/winrt_module_imports.h")
            endif()
        endif()
    endif()
    if(MSVC OR TOOLKIT_CLANG_CL)
        target_link_options(${target} PRIVATE /MANIFEST:NO)
    endif()
    if(TOOLKIT_WINRT_HEADERS AND NOT target MATCHES "ModuleBuilder")
        target_compile_definitions(${target} PRIVATE TOOLKIT_WINRT_HEADERS)
    endif()
    if(NOT TOOLKIT_HEADER_ONLY AND CMAKE_CXX_COMPILER_ID MATCHES "Clang"
            AND NOT target MATCHES "ModuleBuilder|ReferenceModules")
        # clang mangles module-owned inline-function local classes with a
        # different local-scope number for importers (?0? vs ?1?), so each
        # implementation unit force-includes base.h textually before imports.
        # Module interface units must not get it (global module declarations).
        if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
            set(_toolkit_clang_prelude "/FI;toolkit_clang_prelude.h")
        else()
            set(_toolkit_clang_prelude "-include;toolkit_clang_prelude.h")
        endif()
        get_target_property(_toolkit_target_sources ${target} SOURCES)
        foreach(_toolkit_source IN LISTS _toolkit_target_sources)
            if(_toolkit_source MATCHES "\\.(c|cc|cpp|cxx)$")
                set_source_files_properties("${_toolkit_source}"
                    TARGET_DIRECTORY ${target}
                    PROPERTIES COMPILE_OPTIONS "${_toolkit_clang_prelude}")
            endif()
        endforeach()
    endif()
    if(TOOLKIT_HEADER_ONLY)
        set_target_properties(${target} PROPERTIES
            CXX_MODULE_STD OFF
            CXX_SCAN_FOR_MODULES OFF)
    else()
        set_target_properties(${target} PROPERTIES
            CXX_MODULE_STD ON
            CXX_SCAN_FOR_MODULES ON)
    endif()
endfunction()

function(toolkit_link_windowsappsdk target)
    target_link_directories(${target} PRIVATE
        "${TOOLKIT_FOUNDATION_LIB_DIR}"
        "${TOOLKIT_INTERACTIVE_LIB_DIR}")
    target_link_libraries(${target} PRIVATE
        "${TOOLKIT_FOUNDATION_LIB_DIR}/Microsoft.WindowsAppRuntime.lib"
        "${TOOLKIT_FOUNDATION_LIB_DIR}/MRM.lib"
        "${TOOLKIT_INTERACTIVE_LIB_DIR}/Microsoft.UI.Dispatching.lib"
        windowsapp.lib)
endfunction()