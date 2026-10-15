include(FetchContent)

FetchContent_Declare(
        sdl3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        f87239e71e42da91ca317a12eefb82cfbf3393eb # release-3.4.12
        # Our one change to SDL: O(1) buffer tracking in the Vulkan backend
        # (see the comment in the patch). Applied on every fresh download.
        PATCH_COMMAND  ${CMAKE_COMMAND}
                       -DPATCH_FILE=${CMAKE_CURRENT_LIST_DIR}/patches/sdl3-vulkan-track-buffer.patch
                       -P ${CMAKE_CURRENT_LIST_DIR}/patches/apply-patch.cmake
        UPDATE_DISCONNECTED TRUE
)
set(SDL_STATIC ON)
set(SDL_SHARED OFF)
FetchContent_MakeAvailable(sdl3)

foreach(sdl_target SDL3-static SDL3-shared SDL3_test)
    if(TARGET ${sdl_target})
        set_target_properties(${sdl_target} PROPERTIES
                DISABLE_PRECOMPILE_HEADERS ON)
    endif()
endforeach()
