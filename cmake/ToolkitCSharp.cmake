function(toolkit_add_csharp_projection target csproj)
    cmake_parse_arguments(ARG "" "NATIVE_TARGET" "DEPENDS" ${ARGN})

    if(NOT EXISTS "${csproj}")
        message(FATAL_ERROR "C# projection project not found: ${csproj}")
    endif()
    get_filename_component(_dir "${csproj}" DIRECTORY)

    set(_depends ${ARG_DEPENDS})
    if(ARG_NATIVE_TARGET)
        list(APPEND _depends ${ARG_NATIVE_TARGET})
    endif()

    add_custom_target(${target}
        COMMAND "${TOOLKIT_DOTNET_EXECUTABLE}" build "${csproj}"
            --configuration "$<CONFIG>"
            --nologo
            "-p:ToolkitWinmdRoot=${CMAKE_BINARY_DIR}"
        WORKING_DIRECTORY "${_dir}"
        DEPENDS ${_depends}
        COMMENT "Building C#/WinRT projection ${target}"
        VERBATIM
        USES_TERMINAL)
endfunction()