cmake_minimum_required(VERSION 3.16.3...3.19.7 FATAL_ERROR)

project(VespaCLI)

# - Extension meta-information
set(EXTENSION_HOMEPAGE "https://gitlab.kitware.io/devapp/vespacli")
set(EXTENSION_CATEGORY "Vespa")
set(EXTENSION_CONTRIBUTORS "Alexy Pellegrini (Kitware SAS)")
set(EXTENSION_DESCRIPTION "Vespa bridge for Slicer")
set(EXTENSION_ICONURL "https://gitlab.kitware.io/devapp/vespacli/-/raw/master/Data/logo.png")
set(EXTENSION_SCREENSHOTURLS "https://gitlab.kitware.io/devapp/vespacli/-/raw/master/Data/screenshot.png")
set(EXTENSION_DEPENDS "NA")

set(SUPERBUILD_TOPLEVEL_PROJECT inner)

# - Extension dependencies
find_package(Slicer REQUIRED)
include(${Slicer_USE_FILE})
find_package(SlicerExecutionModel REQUIRED)
include(${SlicerExecutionModel_USE_FILE})
# Force install dir to Slicer_DIR so the Slicer macros will output the CLI module executables and XMLs in the right folder
#set(CMAKE_INSTALL_PREFIX "${Slicer_DIR}")

# - SuperBuild setup
option(${EXTENSION_NAME}_SUPERBUILD "Build ${EXTENSION_NAME} and the projects it depends on." ON)
mark_as_advanced(${EXTENSION_NAME}_SUPERBUILD)
if(${EXTENSION_NAME}_SUPERBUILD)
    include("${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild.cmake")
    return()
endif()

# - Extension modules
# - Build Vespa in this project to build only required targets 
include(FetchContent)
FetchContent_Declare(
    Vespa
    GIT_REPOSITORY https://gitlab.kitware.com/vtk-cgal/vespa.git
    GIT_TAG master
    SOURCE_DIR vespa-src
)

FetchContent_GetProperties(Vespa)
if(NOT Vespa_POPULATED)
  FetchContent_Populate(Vespa)
endif()

# EXCLUDE_FROM_ALL to prevent install tree to be installed
add_subdirectory(${CMAKE_CURRENT_BINARY_DIR}/vespa-src ${CMAKE_CURRENT_BINARY_DIR}/vespa-build EXCLUDE_FROM_ALL)
add_subdirectory(VespaCLI)

# - Custom installation
if(WIN32)
    # We don't have any CMake friendly way to get this
    # Assume the .lib and .dll are in the same folder (because we use a specific gmp distribution)
    string(REPLACE ".lib" ".dll" gmp_dll ${GMP_LIBRARY_RELEASE})
    string(REPLACE ".lib" ".dll" mpfr_dll ${MPFR_LIBRARIES})

    install(FILES ${gmp_dll} ${mpfr_dll}
        DESTINATION ${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}
        COMPONENT RuntimeLibraries
        )
else()
    install(FILES ${GMP_LIBRARY_RELEASE} ${MPFR_LIBRARIES}
        DESTINATION ${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}
        COMPONENT RuntimeLibraries
    )

    # generate symlink so Vespa SO can find our gmp and mpfr
    get_filename_component(gmp_so_name ${GMP_LIBRARY_RELEASE} NAME)
    get_filename_component(mpfr_so_name ${MPFR_LIBRARIES} NAME)

    install(CODE "
        execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink ${gmp_so_name} libgmp.so.10
                        WORKING_DIRECTORY \${CMAKE_INSTALL_PREFIX}/${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION})
        message(STATUS \"Generating symlink: \${CMAKE_INSTALL_PREFIX}/${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}/libgmp.so.10\")
        ")

    install(CODE "
        execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink ${mpfr_so_name} libmpfr.so.6
                        WORKING_DIRECTORY \${CMAKE_INSTALL_PREFIX}/${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION})
        message(STATUS \"Generating symlink: \${CMAKE_INSTALL_PREFIX}/${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}/libmpfr.so.6\")
        ")
endif()

# Install vtkCGALAlgorithm.dll/so and vtkCGALPMP.dll/so
install(FILES
    $<TARGET_FILE:vtkCGALAlgorithm>
    $<TARGET_FILE:vtkCGALPMP>
    DESTINATION ${SlicerExecutionModel_DEFAULT_CLI_INSTALL_RUNTIME_DESTINATION}
    COMPONENT RuntimeLibraries
)

set(EXTENSION_CPACK_INSTALL_CMAKE_PROJECTS)
#list(APPEND EXTENSION_CPACK_INSTALL_CMAKE_PROJECTS "${Foo_DIR};Foo;RuntimeLibraries;/")
set(${EXTENSION_NAME}_CPACK_INSTALL_CMAKE_PROJECTS "${EXTENSION_CPACK_INSTALL_CMAKE_PROJECTS}" CACHE STRING "List of external projects to install" FORCE)

#-----------------------------------------------------------------------------
list(APPEND CPACK_INSTALL_CMAKE_PROJECTS "${CMAKE_BINARY_DIR};${EXTENSION_NAME};ALL;/")
list(APPEND CPACK_INSTALL_CMAKE_PROJECTS "${${EXTENSION_NAME}_CPACK_INSTALL_CMAKE_PROJECTS}")
include(${Slicer_EXTENSION_GENERATE_CONFIG})
include(${Slicer_EXTENSION_CPACK})
