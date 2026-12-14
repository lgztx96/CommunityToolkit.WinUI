function(toolkit_compile_idl)
    cmake_parse_arguments(ARG ""
        "PROJECT_DIR;OUTPUT_DIR;PROJECT_NAME;MERGED_WINMD_VAR"
        "IDLS;REF_WINMDS"
        ${ARGN})

    if(NOT ARG_PROJECT_DIR OR NOT ARG_OUTPUT_DIR OR NOT ARG_PROJECT_NAME)
        message(FATAL_ERROR "toolkit_compile_idl: PROJECT_DIR, OUTPUT_DIR and PROJECT_NAME are required")
    endif()
    if(NOT ARG_IDLS)
        message(FATAL_ERROR "toolkit_compile_idl: IDLS is required")
    endif()

    set(_merged "${ARG_OUTPUT_DIR}/Merged")
    file(MAKE_DIRECTORY "${_merged}")

    set(_winmd "${_merged}/${ARG_PROJECT_NAME}.winmd")
    set(_needs_winmd FALSE)
    if(NOT EXISTS "${_winmd}")
        set(_needs_winmd TRUE)
    else()
        foreach(_dep IN LISTS ARG_IDLS ARG_REF_WINMDS)
            if(EXISTS "${_dep}" AND "${_dep}" IS_NEWER_THAN "${_winmd}")
                set(_needs_winmd TRUE)
                break()
            endif()
        endforeach()
        if("${TOOLKIT_WINMDGEN_EXE}" IS_NEWER_THAN "${_winmd}")
            set(_needs_winmd TRUE)
        endif()
    endif()

    if(_needs_winmd)
        set(_cmd "${TOOLKIT_WINMDGEN_EXE}" ${ARG_IDLS} --output "${_winmd}")
        foreach(_ref IN LISTS ARG_REF_WINMDS)
            list(APPEND _cmd --reference "${_ref}")
        endforeach()
        execute_process(
            COMMAND ${_cmd}
            WORKING_DIRECTORY "${ARG_PROJECT_DIR}"
            RESULT_VARIABLE _result
            OUTPUT_VARIABLE _stdout
            ERROR_VARIABLE _stderr)
        if(NOT _result EQUAL 0)
            message(FATAL_ERROR
                "winmdgen failed for ${ARG_PROJECT_NAME} (${_result})\n${_stdout}\n${_stderr}")
        endif()
    endif()

    if(ARG_MERGED_WINMD_VAR)
        set(${ARG_MERGED_WINMD_VAR} "${_winmd}" PARENT_SCOPE)
    endif()
endfunction()
