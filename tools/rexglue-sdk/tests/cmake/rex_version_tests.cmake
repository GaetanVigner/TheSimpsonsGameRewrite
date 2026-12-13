# rex_compute_version cases: cmake -P rex_version_tests.cmake
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/rex_version.cmake")

function(expect_version expected)
    rex_compute_version(got FLOOR_MAJOR 0 FLOOR_MINOR 8 ${ARGN})
    if(NOT got STREQUAL expected)
        message(SEND_ERROR "rex_compute_version(${ARGN}): '${got}', expected '${expected}'")
    else()
        message(STATUS "ok: ${expected}")
    endif()
endfunction()

expect_version("0.8.0" GIT_DESCRIBE_EXACT "v0.8.0" GIT_DESCRIBE_LONG "v0.8.0-0-gabc1234" BRANCH_NAME "main")
expect_version("0.8.1.3-dev.gabc1234" GIT_DESCRIBE_EXACT "" GIT_DESCRIBE_LONG "v0.8.0-3-gabc1234" BRANCH_NAME "main")
expect_version("0.8.1.3-rc.gabc1234" GIT_DESCRIBE_EXACT "" GIT_DESCRIBE_LONG "v0.8.0-3-gabc1234" BRANCH_NAME "release/0.8")
expect_version("0.8.0.33-dev.g9c9874b5" GIT_DESCRIBE_EXACT "" GIT_DESCRIBE_LONG "v0.0.6.5-33-g9c9874b5" BRANCH_NAME "")
expect_version("0.8.0.0-dev.unknown" GIT_DESCRIBE_EXACT "" GIT_DESCRIBE_LONG "v2026.11.26-4-g9c9874b5" BRANCH_NAME "main")
expect_version("0.8.0.0-dev.unknown" GIT_DESCRIBE_EXACT "v2026.12.13" GIT_DESCRIBE_LONG "v2026.12.13-0-g9c9874b5" BRANCH_NAME "")
expect_version("0.8.0.0-dev.unknown" GIT_DESCRIBE_EXACT "" GIT_DESCRIBE_LONG "" BRANCH_NAME "")
