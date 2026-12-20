function(toolkit_generate_pri target)
    cmake_parse_arguments(ARG ""
        "PROJECT_DIR;XAML_OUTPUT_DIR;STAGE_DIR;PROJECT_NAME;PRI_INDEX_NAME;OUTPUT"
        "PAGES;PRI_RESOURCES"
        ${ARGN})

    if(NOT ARG_XAML_OUTPUT_DIR OR NOT ARG_STAGE_DIR OR NOT ARG_PROJECT_NAME)
        message(FATAL_ERROR
            "toolkit_generate_pri: XAML_OUTPUT_DIR, STAGE_DIR and PROJECT_NAME are required")
    endif()
    if(NOT ARG_PRI_INDEX_NAME)
        set(ARG_PRI_INDEX_NAME "${ARG_PROJECT_NAME}")
    endif()
    if(NOT ARG_OUTPUT)
        set(ARG_OUTPUT "${ARG_STAGE_DIR}/${ARG_PROJECT_NAME}.pri")
    endif()

    file(MAKE_DIRECTORY "${ARG_STAGE_DIR}/embed")
    set(_embed_files "")
    set(_embed_number 0)
    foreach(_rel IN LISTS ARG_PAGES)
        string(REGEX REPLACE "[.]xaml$" ".xbf" _xbf_rel "${_rel}")
        set(_xbf_src "${ARG_XAML_OUTPUT_DIR}/${_xbf_rel}")
        if(NOT EXISTS "${_xbf_src}")
            message(FATAL_ERROR "XBF not generated for ${_rel} (expected ${_xbf_src})")
        endif()
        set(_xbf_dst "${ARG_STAGE_DIR}/embed/${ARG_PRI_INDEX_NAME}/${_xbf_rel}")
        get_filename_component(_xbf_dir "${_xbf_dst}" DIRECTORY)
        file(MAKE_DIRECTORY "${_xbf_dir}")
        configure_file("${_xbf_src}" "${_xbf_dst}" COPYONLY)
        toolkit_windows_path(_item "${ARG_PRI_INDEX_NAME}/${_xbf_rel}")
        if(_embed_number GREATER 0)
            string(APPEND _embed_files "\n")
        endif()
        math(EXPR _embed_number "${_embed_number} + 1")
        string(APPEND _embed_files "${_item}")
    endforeach()
    file(WRITE "${ARG_STAGE_DIR}/embed/embed.resfiles" "${_embed_files}\n")

    set(_resource_files "")
    set(_resource_number 0)
    foreach(_rel IN LISTS ARG_PRI_RESOURCES)
        set(_src "${ARG_PROJECT_DIR}/${_rel}")
        if(NOT EXISTS "${_src}")
            message(FATAL_ERROR "PRI resource not found: ${_src}")
        endif()
        set(_dst "${ARG_STAGE_DIR}/resources/${ARG_PRI_INDEX_NAME}/${_rel}")
        get_filename_component(_dst_dir "${_dst}" DIRECTORY)
        file(MAKE_DIRECTORY "${_dst_dir}")
        configure_file("${_src}" "${_dst}" COPYONLY)
        toolkit_windows_path(_item "${_dst}")
        if(_resource_number GREATER 0)
            string(APPEND _resource_files "\n")
        endif()
        math(EXPR _resource_number "${_resource_number} + 1")
        string(APPEND _resource_files "${_item}")
    endforeach()
    file(WRITE "${ARG_STAGE_DIR}/resources.resfiles" "${_resource_files}\n")

    set(_default_qualifiers "    <default>
      <qualifier name=\"Language\" value=\"en-US\" />
      <qualifier name=\"Contrast\" value=\"standard\" />
      <qualifier name=\"Scale\" value=\"200\" />
      <qualifier name=\"HomeRegion\" value=\"001\" />
      <qualifier name=\"TargetSize\" value=\"256\" />
      <qualifier name=\"LayoutDirection\" value=\"LTR\" />
      <qualifier name=\"DXFeatureLevel\" value=\"DX9\" />
      <qualifier name=\"Configuration\" value=\"\" />
      <qualifier name=\"AlternateForm\" value=\"\" />
      <qualifier name=\"Platform\" value=\"UAP\" />
    </default>")
    set(_index_entries "")
    if(ARG_PAGES)
        string(APPEND _index_entries "  <index root=\"embed\" startIndexAt=\"embed.resfiles\">
${_default_qualifiers}
    <indexer-config type=\"RESFILES\" qualifierDelimiter=\".\" />
    <indexer-config type=\"EMBEDFILES\" />
  </index>
")
    endif()
    if(ARG_PRI_RESOURCES)
        string(APPEND _index_entries "  <index root=\"\\\" startIndexAt=\"resources.resfiles\">
${_default_qualifiers}
    <indexer-config type=\"RESW\" convertDotsToSlashes=\"true\" initialPath=\"${ARG_PRI_INDEX_NAME}\" />
    <indexer-config type=\"RESJSON\" initialPath=\"${ARG_PRI_INDEX_NAME}\" />
    <indexer-config type=\"RESFILES\" qualifierDelimiter=\".\" />
  </index>
")
    endif()
    if(NOT _index_entries)
        file(WRITE "${ARG_STAGE_DIR}/empty.resfiles" "")
        string(APPEND _index_entries "  <index root=\"\\\" startIndexAt=\"empty.resfiles\">
${_default_qualifiers}
    <indexer-config type=\"RESFILES\" qualifierDelimiter=\".\" />
  </index>
")
    endif()

    set(_config "${ARG_STAGE_DIR}/priconfig.xml")
    file(WRITE "${_config}" "<?xml version=\"1.0\" encoding=\"utf-8\"?>
<resources targetOsVersion=\"10.0.0\" majorVersion=\"1\">
${_index_entries}</resources>
")
    execute_process(
        COMMAND "${TOOLKIT_MAKEPRI_EXE}" new
            /pr "${ARG_STAGE_DIR}"
            /cf "${_config}"
            /of "${ARG_OUTPUT}"
            /in "${ARG_PRI_INDEX_NAME}"
            /o
        RESULT_VARIABLE _result
        OUTPUT_VARIABLE _stdout
        ERROR_VARIABLE _stderr)
    if(NOT _result EQUAL 0 OR NOT EXISTS "${ARG_OUTPUT}")
        message(FATAL_ERROR
            "makepri failed for ${target} (${_result})\n${_stdout}\n${_stderr}")
    endif()
    configure_file("${ARG_OUTPUT}" "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PROJECT_NAME}.pri" COPYONLY)
    if(ARG_PAGES)
        file(COPY "${ARG_STAGE_DIR}/embed/${ARG_PRI_INDEX_NAME}/"
            DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PRI_INDEX_NAME}")
    endif()
endfunction()

function(toolkit_add_component_pri target)
    cmake_parse_arguments(ARG ""
        "PROJECT_DIR;CODEGEN_DIR;PROJECT_NAME;PRI_INDEX_NAME;OUTPUT"
        "PAGES;PRI_RESOURCES"
        ${ARGN})

    if(NOT ARG_PROJECT_DIR OR NOT ARG_CODEGEN_DIR OR NOT ARG_PROJECT_NAME)
        message(FATAL_ERROR
            "toolkit_add_component_pri: PROJECT_DIR, CODEGEN_DIR and PROJECT_NAME are required")
    endif()
    if(NOT ARG_PRI_INDEX_NAME)
        set(ARG_PRI_INDEX_NAME "${ARG_PROJECT_NAME}")
    endif()
    if(NOT ARG_OUTPUT)
        set(ARG_OUTPUT "${ARG_CODEGEN_DIR}/${ARG_PROJECT_NAME}.pri")
    endif()

    toolkit_generate_pri(${target}
        PROJECT_DIR "${ARG_PROJECT_DIR}"
        XAML_OUTPUT_DIR "${ARG_CODEGEN_DIR}/Generated Files"
        STAGE_DIR "${ARG_CODEGEN_DIR}/pri"
        PROJECT_NAME "${ARG_PROJECT_NAME}"
        PRI_INDEX_NAME "${ARG_PRI_INDEX_NAME}"
        PAGES ${ARG_PAGES}
        PRI_RESOURCES ${ARG_PRI_RESOURCES}
        OUTPUT "${ARG_OUTPUT}")

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${ARG_OUTPUT}"
            "$<TARGET_FILE_DIR:${target}>"
        COMMENT "Copying the component PRI next to the DLL")
endfunction()
