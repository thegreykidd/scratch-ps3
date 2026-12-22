set(SE_DEFAULT_OUTPUT_NAME "scratch-ps3")
set(SE_APP_TITLEID "SEPS30001" CACHE STRING "Title ID of the PS3 package." FORCE)

set(SE_RENDERER_VALID_OPTIONS "sdl2")
set(SE_WINDOWING_VALID_OPTIONS "sdl2")
set(SE_AUDIO_ENGINE_VALID_OPTIONS "sdl2")
set(SE_DEPS_VALID_OPTIONS "fallback" "system")
set(SE_LUA_BACKEND_VALID_OPTIONS "fallback" "lua51")
set(SE_ALLOW_JS_EXTENSIONS OFF)
set(SE_ALLOW_CUSTOM_EXTENSIONS OFF)
set(SE_SVG OFF CACHE BOOL "Enable support for SVG images." FORCE)
set(SE_JS_EXTENSIONS OFF CACHE BOOL "Enable support for JavaScript extensions." FORCE)
set(SE_CUSTOM_EXTENSIONS OFF CACHE BOOL "Enable support for custom extensions." FORCE)

set(SE_CACHING_DEFAULT ON)
set(SE_BUNDLE_DEFAULT OFF)

set(SE_ALLOW_BUNDLE ON)
set(SE_ALLOW_CLOUDVARS OFF)
set(SE_ALLOW_DOWNLOAD OFF)
set(SE_ALLOW_SOUND_CACHE OFF)
set(SE_TLS_BACKEND_VALID_OPTIONS "mbedtls")
set(SE_TLS_BACKEND_PRIORITY "mbedtls")

set(SE_HAS_THREADS ON)
set(SE_HAS_TOUCH FALSE)
set(SE_HAS_MOUSE FALSE)
set(SE_HAS_KEYBOARD FALSE)
set(SE_HAS_CONTROLLER TRUE)

set(SE_PLATFORM_DEFINITIONS "__PS3__")
set(SE_PLATFORM "ps3")

macro(package_platform)
    find_program(PS3_MAKE_FSELF make_fself HINTS "$ENV{PS3DEV}/bin" "$ENV{PS3DEV}/host/bin")
    find_program(PS3_MAKE_SELF make_self_npdrm HINTS "$ENV{PS3DEV}/bin" "$ENV{PS3DEV}/host/bin")
    find_program(PS3_MAKE_SELF_PLAIN make_self HINTS "$ENV{PS3DEV}/bin" "$ENV{PS3DEV}/host/bin")

    set(COPY_ASSETS_COMMAND)
    if(NOT SE_BUNDLE)
        set(COPY_ASSETS_COMMAND
            COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/romfs"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/romfs" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/romfs"
        )
    endif()

    set(CONVERT_ELF_COMMAND
        COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_BINARY_DIR}/scratch-everywhere" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/EBOOT.BIN"
    )
    if(PS3_MAKE_FSELF)
        set(CONVERT_ELF_COMMAND
            COMMAND "${PS3_MAKE_FSELF}" "${CMAKE_CURRENT_BINARY_DIR}/scratch-everywhere" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/EBOOT.BIN"
        )
    elseif(PS3_MAKE_SELF)
        set(CONVERT_ELF_COMMAND
            COMMAND "${PS3_MAKE_SELF}" "${CMAKE_CURRENT_BINARY_DIR}/scratch-everywhere" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/EBOOT.BIN"
        )
    elseif(PS3_MAKE_SELF_PLAIN)
        set(CONVERT_ELF_COMMAND
            COMMAND "${PS3_MAKE_SELF_PLAIN}" "${CMAKE_CURRENT_BINARY_DIR}/scratch-everywhere" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle/EBOOT.BIN"
        )
    endif()

    add_custom_command(TARGET scratch-everywhere POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle"
        ${CONVERT_ELF_COMMAND}
        ${COPY_ASSETS_COMMAND}
        COMMAND ${CMAKE_COMMAND} -E tar "cfv" "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}.zip" --format=zip -- "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}-bundle"
        COMMAND bash "${CMAKE_CURRENT_SOURCE_DIR}/scripts/package_ps3.sh"
            "${CMAKE_CURRENT_BINARY_DIR}/scratch-everywhere"
            "${CMAKE_CURRENT_SOURCE_DIR}/romfs"
            "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}.zip"
            "${CMAKE_CURRENT_BINARY_DIR}/${SE_OUTPUT_NAME}.pkg"
        COMMENT "Packaging..."
    )
    # __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED
endmacro()
