# C++/WinRT module and projection generation.

function(toolkit_cppwinrt_modules target)
    cmake_parse_arguments(ARG "HEADER_ONLY"
        "OUTPUT_DIR"
        "INPUT_WINMDS;REF_WINMDS;MODULE_INCLUDE;MODULE_EXCLUDE"
        ${ARGN})

    if(NOT ARG_OUTPUT_DIR)
        message(FATAL_ERROR "toolkit_cppwinrt_modules: OUTPUT_DIR is required")
    endif()
    if(NOT ARG_INPUT_WINMDS)
        message(FATAL_ERROR "toolkit_cppwinrt_modules: INPUT_WINMDS is required")
    endif()

    file(MAKE_DIRECTORY "${ARG_OUTPUT_DIR}")
    set(_cmd "${TOOLKIT_CPPWINRT_EXE}" -overwrite -prefix -opt)
    if(NOT ARG_HEADER_ONLY)
        list(APPEND _cmd -modules)
        if(ARG_MODULE_INCLUDE)
            list(APPEND _cmd -module_include ${ARG_MODULE_INCLUDE})
        endif()
        if(ARG_MODULE_EXCLUDE)
            list(APPEND _cmd -module_exclude ${ARG_MODULE_EXCLUDE})
        endif()
    endif()
    foreach(_winmd IN LISTS ARG_INPUT_WINMDS)
        list(APPEND _cmd -in "${_winmd}")
    endforeach()
    foreach(_winmd IN LISTS ARG_REF_WINMDS)
        list(APPEND _cmd -ref "${_winmd}")
    endforeach()
    list(APPEND _cmd -out "${ARG_OUTPUT_DIR}")

    execute_process(
        COMMAND ${_cmd}
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _stdout
        ERROR_VARIABLE _stderr)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR
            "cppwinrt failed for ${target} (${_result})\n${_stdout}\n${_stderr}")
    endif()

    if(ARG_HEADER_ONLY)
        target_include_directories(${target} INTERFACE "${ARG_OUTPUT_DIR}")
        return()
    endif()

    file(GLOB _ixx_files "${ARG_OUTPUT_DIR}/winrt/*.ixx")
    if(NOT _ixx_files)
        message(FATAL_ERROR "cppwinrt produced no module interfaces in ${ARG_OUTPUT_DIR}/winrt")
    endif()

    target_include_directories(${target} PUBLIC "${ARG_OUTPUT_DIR}")

    target_sources(${target} PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS "${ARG_OUTPUT_DIR}/winrt"
        FILES ${_ixx_files})
endfunction()

function(toolkit_cppwinrt_component target)
    cmake_parse_arguments(ARG "HEADER_ONLY;FASTABI"
        "OUTPUT_DIR;COMPONENT_WINMD;COMPONENT_NAME;COMPONENT_SOURCES_DIR;PCH;GENERATED_SOURCES_VAR;PROJECT_DIR"
        "REF_WINMDS;MODULE_INCLUDE;MODULE_EXCLUDE"
        ${ARGN})

    if(TOOLKIT_HEADER_ONLY)
        set(ARG_HEADER_ONLY TRUE)
    endif()

    if(NOT ARG_OUTPUT_DIR OR NOT ARG_COMPONENT_WINMD OR NOT ARG_COMPONENT_NAME)
        message(FATAL_ERROR
            "toolkit_cppwinrt_component: OUTPUT_DIR, COMPONENT_WINMD and COMPONENT_NAME are required")
    endif()

    file(MAKE_DIRECTORY "${ARG_OUTPUT_DIR}")
    set(_sources "${ARG_COMPONENT_SOURCES_DIR}")
    if(_sources)
        file(MAKE_DIRECTORY "${_sources}")
    endif()

    set(_cmd
        "${TOOLKIT_CPPWINRT_EXE}" -overwrite -prefix -opt)
    get_target_property(_target_type ${target} TYPE)
    set(_component_lib "")
    if(_target_type STREQUAL "STATIC_LIBRARY")
        string(MAKE_C_IDENTIFIER "${ARG_COMPONENT_NAME}" _component_lib)
        string(TOLOWER "${_component_lib}" _component_export)
        list(APPEND _cmd -library "${_component_lib}")
    endif()
    if(ARG_FASTABI)
        list(APPEND _cmd -fastabi)
    endif()
    if(NOT ARG_HEADER_ONLY)
        list(APPEND _cmd -modules)
    endif()
    if(NOT ARG_HEADER_ONLY AND ARG_MODULE_INCLUDE)
        list(APPEND _cmd -module_include ${ARG_MODULE_INCLUDE})
    endif()
    if(NOT ARG_HEADER_ONLY AND ARG_MODULE_EXCLUDE)
        list(APPEND _cmd -module_exclude ${ARG_MODULE_EXCLUDE})
    endif()
    list(APPEND _cmd -name "${ARG_COMPONENT_NAME}")
    foreach(_winmd IN LISTS ARG_COMPONENT_WINMD)
        list(APPEND _cmd -in "${_winmd}")
    endforeach()
    if(_sources)
        list(APPEND _cmd -comp "${_sources}")
    endif()
    if(ARG_PCH)
        list(APPEND _cmd -pch "${ARG_PCH}")
    endif()
    foreach(_winmd IN LISTS ARG_REF_WINMDS)
        list(APPEND _cmd -ref "${_winmd}")
    endforeach()
    list(APPEND _cmd -out "${ARG_OUTPUT_DIR}")

    execute_process(
        COMMAND ${_cmd}
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _stdout
        ERROR_VARIABLE _stderr)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR
            "cppwinrt component projection failed for ${target} (${_result})\n${_stdout}\n${_stderr}")
    endif()

    target_include_directories(${target} PUBLIC "${ARG_OUTPUT_DIR}")

    if(NOT ARG_HEADER_ONLY)
        file(GLOB _ixx_files
            "${ARG_OUTPUT_DIR}/winrt/winrt.${ARG_COMPONENT_NAME}.ixx"
            "${ARG_OUTPUT_DIR}/winrt/winrt.${ARG_COMPONENT_NAME}.*.ixx")
        if(NOT _ixx_files)
            message(FATAL_ERROR
                "cppwinrt did not produce component module interfaces in ${ARG_OUTPUT_DIR}/winrt")
        endif()
        set(_base_dirs "${ARG_OUTPUT_DIR}/winrt")

        target_sources(${target} PUBLIC
            FILE_SET CXX_MODULES
            BASE_DIRS ${_base_dirs}
            FILES ${_ixx_files})
    endif()

    target_sources(${target} PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/toolkit_static_activation.cpp")
    if(_target_type STREQUAL "STATIC_LIBRARY")
        target_compile_definitions(${target} PRIVATE
            TOOLKIT_STATIC_ACTIVATION
            TOOLKIT_STATIC_COMPONENT_LIB=${_component_lib}
            TOOLKIT_STATIC_EXPORT_NAME=${_component_export}
            "TOOLKIT_STATIC_COMPONENT_PREFIX=\"${ARG_COMPONENT_NAME}.\"")
    endif()

    if(ARG_FASTABI)
        target_link_libraries(${target} PRIVATE "${TOOLKIT_CPPWINRT_FAST_FORWARDER_LIB}")
    endif()

    if(ARG_GENERATED_SOURCES_VAR)
        set(${ARG_GENERATED_SOURCES_VAR}
            "${ARG_OUTPUT_DIR}/module.g.cpp"
            PARENT_SCOPE)
    endif()
endfunction()

# Reference projection headers needed by downstream components.
function(toolkit_cppwinrt_dependency_headers target)
    cmake_parse_arguments(ARG "HEADER_ONLY;FASTABI"
        "OUTPUT_DIR;MODULE_IXX_VAR"
        "DEP_WINMDS;REF_WINMDS;MODULE_INCLUDE"
        ${ARGN})

    if(NOT ARG_OUTPUT_DIR OR NOT ARG_DEP_WINMDS)
        message(FATAL_ERROR
            "toolkit_cppwinrt_dependency_headers: OUTPUT_DIR and DEP_WINMDS are required")
    endif()

    file(MAKE_DIRECTORY "${ARG_OUTPUT_DIR}")
    set(_cmd "${TOOLKIT_CPPWINRT_EXE}" -overwrite -prefix -opt)
    if(ARG_FASTABI)
        list(APPEND _cmd -fastabi)
    endif()
    if(ARG_MODULE_INCLUDE AND NOT ARG_HEADER_ONLY)
        list(APPEND _cmd -modules -module_include ${ARG_MODULE_INCLUDE})
    endif()
    foreach(_winmd IN LISTS ARG_DEP_WINMDS)
        list(APPEND _cmd -in "${_winmd}")
    endforeach()
    foreach(_winmd IN LISTS ARG_REF_WINMDS)
        list(APPEND _cmd -ref "${_winmd}")
    endforeach()
    list(APPEND _cmd -out "${ARG_OUTPUT_DIR}")

    execute_process(
        COMMAND ${_cmd}
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _stdout
        ERROR_VARIABLE _stderr)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR
            "cppwinrt dependency projection failed for ${target} (${_result})\n${_stdout}\n${_stderr}")
    endif()

    if(ARG_HEADER_ONLY)
        target_include_directories(${target} INTERFACE "${ARG_OUTPUT_DIR}")
        return()
    endif()
    target_include_directories(${target} BEFORE PUBLIC "${ARG_OUTPUT_DIR}")

    if(ARG_MODULE_IXX_VAR)
        set(_module_ixx "")
        foreach(_namespace IN LISTS ARG_MODULE_INCLUDE)
            set(_candidate "${ARG_OUTPUT_DIR}/winrt/winrt.${_namespace}.ixx")
            if(EXISTS "${_candidate}")
                list(APPEND _module_ixx "${_candidate}")
            endif()
        endforeach()
        if(NOT _module_ixx)
            message(FATAL_ERROR
                "cppwinrt dependency projection produced no module interfaces in ${ARG_OUTPUT_DIR}/winrt")
        endif()
        set(${ARG_MODULE_IXX_VAR} "${_module_ixx}" PARENT_SCOPE)
    endif()
endfunction()
