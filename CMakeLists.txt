cmake_minimum_required(VERSION 3.7)

project(VespaCLI)

# Extension meta-information
set(EXTENSION_HOMEPAGE "https://gitlab.kitware.io/devapp/vespacli")
set(EXTENSION_CATEGORY "Vespa")
set(EXTENSION_CONTRIBUTORS "Alexy Pellegrini (Kitware SAS)")
set(EXTENSION_DESCRIPTION "Vespa bridge for Slicer")
set(EXTENSION_ICONURL "https://gitlab.kitware.io/devapp/vespacli/-/raw/master/Data/logo.png")
set(EXTENSION_SCREENSHOTURLS "https://gitlab.kitware.io/devapp/vespacli/-/raw/master/Data/screenshot.png")
set(EXTENSION_DEPENDS "NA")

find_package(SlicerExecutionModel REQUIRED)
include(${SlicerExecutionModel_USE_FILE})
find_package(Slicer REQUIRED)
include(${Slicer_USE_FILE})
# Force install dir to Slicer_DIR so the Slicer macros will output the CLI module executables and XMLs in the right folder
set(CMAKE_INSTALL_PREFIX ${Slicer_DIR})

if(NOT VESPACLI_NO_SUPERBUILD)
    include(FetchContent)
    set(FETCHCONTENT_BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})

    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 OLD) # use archive timestamp with all versions of CMake
    endif()

    include(${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild/Boost.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild/Eigen.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild/CGAL.cmake)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild/Vespa.cmake)
add_subdirectory(VespaCLI VespaCLI-build)

# We don't have any CMake friendly way to get this...
string(REPLACE ".lib" ".dll" gmp_dll ${GMP_LIBRARY_RELEASE})
string(REPLACE ".lib" ".dll" mpfr_dll ${MPFR_LIBRARIES})

install(FILES
        $<TARGET_FILE:vtkCGALAlgorithm>
        $<TARGET_FILE:vtkCGALDelaunay>
        $<TARGET_FILE:vtkCGALPMP>
        ${gmp_dll}
        ${mpfr_dll}
    DESTINATION
        ${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}
    COMPONENT RuntimeLibraries
    )

include(${Slicer_EXTENSION_CPACK})
