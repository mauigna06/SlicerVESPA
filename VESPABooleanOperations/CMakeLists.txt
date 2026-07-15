#-----------------------------------------------------------------------------
set(MODULE_NAME VESPABooleanOperations)

#-----------------------------------------------------------------------------

#
# SlicerExecutionModel
#
find_package(SlicerExecutionModel REQUIRED)
include(${SlicerExecutionModel_USE_FILE})

#-----------------------------------------------------------------------------
# EXECUTABLE_ONLY is required for license compliance, not just packaging
# convenience: shared-library CLI modules are loaded and run inside the main
# Slicer process, while executable CLIs always run as a separate process
# communicating through files and command-line arguments ("mere aggregation"),
# which keeps GPL CGAL/VESPA code out of the calling application's process.
slicerMacroBuildCLI(
  NAME ${MODULE_NAME}
  TARGET_LIBRARIES
    vtkCGALPMP
    vtkCGALAlgorithm
    CGAL::CGAL
    VTK::CommonCore
    VTK::CommonDataModel
    VTK::FiltersCore
    VTK::FiltersGeneral
    VTK::FiltersModeling
    VTK::IOLegacy
    VTK::IOXML
    VTK::IOGeometry
  EXECUTABLE_ONLY
  )

#-----------------------------------------------------------------------------
if(BUILD_TESTING)
  # add_subdirectory(Testing)
endif()
