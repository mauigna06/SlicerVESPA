cmake_minimum_required(VERSION 3.16.3...3.29 FATAL_ERROR)

project(SlicerVESPA)

#-----------------------------------------------------------------------------
# Extension meta-information
set(EXTENSION_HOMEPAGE "https://gitlab.kitware.com/vtk/meshing/SlicerVESPA#slicervespa")
set(EXTENSION_CATEGORY "VESPA")
set(EXTENSION_CONTRIBUTORS "Alexy Pellegrini (Kitware SAS), Mauro I. Dominguez, Jean-Christophe Fillion-Robin (Kitware Inc.)")
set(EXTENSION_DESCRIPTION [=[SlicerVESPA provides a set of command-line (CLI) modules for surface-mesh processing, powered by CGAL (the Computational Geometry Algorithms Library) through Kitware's VESPA VTK filters. The modules cover alpha wrapping, boolean operations (union/intersection/difference), isotropic remeshing, mesh subdivision, hole/patch filling, and shape smoothing.

Because CGAL is dual-licensed, the distributed CLI binaries link GPLv3 code and are therefore governed by the GPLv3 license; the extension's own source code is unaffected. For details, see the VESPA repository (https://gitlab.kitware.com/vtk/meshing/vespa) and the CGAL website (https://www.cgal.org/).]=])
set(EXTENSION_ICONURL "https://gitlab.kitware.com/vtk/meshing/SlicerVESPA/-/raw/master/Data/logo.png")
set(EXTENSION_SCREENSHOTURLS "https://gitlab.kitware.com/vtk/meshing/SlicerVESPA/-/raw/master/Data/screenshot.png")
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

find_package(CGAL 6.0 REQUIRED)
# vespa's config module pulls in Eigen3 and creates the CGAL::Eigen3_support
# target that its exported vtkCGAL* targets require, via find_dependency.
find_package(vespa REQUIRED)

#-----------------------------------------------------------------------------
# Extension modules
add_subdirectory(SlicerVESPA)
## NEXT_MODULE

set(CPACK_INSTALL_CMAKE_PROJECTS "${CPACK_INSTALL_CMAKE_PROJECTS};${CMAKE_BINARY_DIR};${EXTENSION_NAME};ALL;/")

#-----------------------------------------------------------------------------
include(${Slicer_EXTENSION_GENERATE_CONFIG})
include(${Slicer_EXTENSION_CPACK})
