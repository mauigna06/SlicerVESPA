cmake_minimum_required(VERSION 3.16.3...3.29 FATAL_ERROR)

project(SlicerVESPA)

#-----------------------------------------------------------------------------
# Extension meta-information
set(EXTENSION_HOMEPAGE "https://github.com/mauigna06/SlicerVESPA")
set(EXTENSION_CATEGORY "Surface Models")
set(EXTENSION_CONTRIBUTORS "Mauro I. Dominguez")
set(EXTENSION_DESCRIPTION "Robust mesh boolean operations (union, intersection, difference) powered by CGAL exact corefinement through Kitware's VESPA library, exposed as a command-line (separate-process) module. NOTE: although this extension's own source code is BSD-3-Clause, the distributed binaries link CGAL and are therefore governed by the GPLv3 license.")
set(EXTENSION_ICONURL "https://raw.githubusercontent.com/mauigna06/SlicerVESPA/main/SlicerVESPA.png")
set(EXTENSION_SCREENSHOTURLS "")
set(EXTENSION_DEPENDS "NA")
set(EXTENSION_BUILD_SUBDIRECTORY inner-build)

set(SUPERBUILD_TOPLEVEL_PROJECT inner)

#-----------------------------------------------------------------------------
# Extension dependencies
find_package(Slicer REQUIRED)
include(${Slicer_USE_FILE})
mark_as_superbuild(Slicer_DIR)

find_package(Git REQUIRED)
mark_as_superbuild(GIT_EXECUTABLE)

#-----------------------------------------------------------------------------
# SuperBuild setup
option(${EXTENSION_NAME}_SUPERBUILD "Build ${EXTENSION_NAME} and the projects it depends on." ON)
mark_as_advanced(${EXTENSION_NAME}_SUPERBUILD)
if(${EXTENSION_NAME}_SUPERBUILD)
  include("${CMAKE_CURRENT_SOURCE_DIR}/SuperBuild.cmake")
  return()
endif()

#-----------------------------------------------------------------------------
# Inner build: the CLI module linking the (static) vespa libraries.
# The vespa export references CGAL::CGAL and CGAL::Eigen3_support, so CGAL
# and Eigen3 must be found (and the Eigen3 support target created) first.
find_package(CGAL 6.0 REQUIRED)
find_package(Eigen3 3.2.0 REQUIRED)
include(CGAL_Eigen3_support)
find_package(vespa REQUIRED)

add_subdirectory(VESPABooleanOperations)

#-----------------------------------------------------------------------------
# vespa is linked statically and CGAL is header-only, so only this inner
# project needs to be packaged.
set(CPACK_INSTALL_CMAKE_PROJECTS "${CPACK_INSTALL_CMAKE_PROJECTS};${CMAKE_BINARY_DIR};${EXTENSION_NAME};ALL;/")

#-----------------------------------------------------------------------------
include(${Slicer_EXTENSION_GENERATE_CONFIG})
include(${Slicer_EXTENSION_CPACK})
