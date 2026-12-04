# cmake -DREPO=<git dir> -DPATCH=<file> -P ApplyPatch.cmake
# Applies PATCH to REPO once: skipped when it already reverses cleanly (re-configure).
execute_process(COMMAND git -C "${REPO}" apply --reverse --check "${PATCH}"
                RESULT_VARIABLE already_applied OUTPUT_QUIET ERROR_QUIET)
if(NOT already_applied EQUAL 0)
  execute_process(COMMAND git -C "${REPO}" apply "${PATCH}" COMMAND_ERROR_IS_FATAL ANY)
endif()
