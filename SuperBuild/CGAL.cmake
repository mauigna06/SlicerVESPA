message(STATUS "CGAL superbuild")

if("${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")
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

    list(APPEND vespa_cli_deps "vespa-cgal-dependencies")
else()
    # Manually locate GMP and MPFR. Assume they are installed on the system (very common)
    find_library(GMP_LIBRARIES NAMES libgmp.so REQUIRED)
    find_file(GMP_HEADER NAMES gmp.h REQUIRED)
    message(STATUS "Found GMP ${GMP_LIBRARIES}")
    cmake_path(GET GMP_HEADER ROOT_PATH GMP_INCLUDE_DIR)
    set(GMP_LIBRARY_DEBUG ${GMP_LIBRARIES})
    set(GMP_LIBRARY_RELEASE ${GMP_LIBRARIES})
    
    find_library(MPFR_LIBRARIES NAMES libmpfr.so REQUIRED)
    find_file(MPFR_HEADER NAMES mpfr.h REQUIRED)
    message(STATUS "Found MPFR ${MPFR_LIBRARIES}")
    cmake_path(GET MPFR_HEADER ROOT_PATH MPFR_INCLUDE_DIR)
    cmake_path(GET MPFR_LIBRARIES ROOT_PATH MPFR_LIBRARIES_DIR)
endif()

FetchContent_Declare(
    vespa-cgal
    GIT_REPOSITORY https://github.com/CGAL/cgal.git
    GIT_TAG v5.5.1
    GIT_SHALLOW TRUE
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
)

set(CGAL_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-cgal-src)
list(APPEND vespa_cli_deps "vespa-cgal")
