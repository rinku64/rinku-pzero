# Applies one patch to a fetched dependency (run from its source folder):
#   cmake -DPATCH_FILE=<file.patch> -P apply-patch.cmake
# Does nothing if the patch is already applied, and stops the build if it
# does not apply, so a dependency update cannot silently drop it.

execute_process(
        COMMAND git apply --reverse --check "${PATCH_FILE}"
        RESULT_VARIABLE already_applied
        OUTPUT_QUIET ERROR_QUIET)

if(already_applied EQUAL 0)
    message(STATUS "Patch already applied: ${PATCH_FILE}")
    return()
endif()

execute_process(
        COMMAND git apply --whitespace=nowarn "${PATCH_FILE}"
        RESULT_VARIABLE apply_result)

if(NOT apply_result EQUAL 0)
    message(FATAL_ERROR "Could not apply ${PATCH_FILE}")
endif()

message(STATUS "Applied patch: ${PATCH_FILE}")
