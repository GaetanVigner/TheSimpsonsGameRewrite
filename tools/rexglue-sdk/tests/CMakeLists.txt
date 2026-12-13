# ReXGlue Tests
# Test infrastructure for PPC instruction validation and unit tests

# Unit tests for core components
add_subdirectory(unit)

# The version computed from git describe (cmake/rex_version.cmake)
add_test(NAME rex_version_tests COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/rex_version_tests.cmake)

# PPC instruction tests (requires PPC toolchain)
add_subdirectory(ppc)
