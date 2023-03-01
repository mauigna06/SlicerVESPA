message(STATUS "Eigen superbuild")

if(NOT DEFINED EIGEN3_INCLUDE_DIR)
    FetchContent_Declare(
        vespa-eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
    )

    set(EIGEN3_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-eigen-src)
    list(APPEND vespa_cli_deps "vespa-eigen")
endif()
