message(STATUS "CGAL superbuild")

if(NOT "${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")
    message(FATAL_ERROR "Only windows is supported")
endif()

FetchContent_Declare(
    vespa-cgal-dependencies
    URL https://github.com/CGAL/cgal/releases/download/v5.5.1/CGAL-5.5.1-win64-auxiliary-libraries-gmp-mpfr.zip
)

set(GMP_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/include)
set(GMP_LIBRARY_DEBUG ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/lib/libgmp-10.lib)
set(GMP_LIBRARY_RELEASE ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/lib/libgmp-10.lib)
set(MPFR_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/include)
set(MPFR_LIBRARIES ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/lib/libmpfr-4.lib)
set(MPFR_LIBRARIES_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-dependencies-src/gmp/lib)

FetchContent_Declare(
    vespa-cgal
    GIT_REPOSITORY https://github.com/CGAL/cgal.git
    GIT_TAG v5.5.1
    GIT_SHALLOW TRUE
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
)

set(CGAL_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-src)
list(APPEND vespa_cli_deps "vespa-cgal-dependencies")
list(APPEND vespa_cli_deps "vespa-cgal")
