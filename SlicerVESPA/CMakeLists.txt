find_package(SlicerExecutionModel REQUIRED)
include(${SlicerExecutionModel_USE_FILE})

# CGAL, Eigen3 and vespa were found in the top-level CMakeLists.txt; their
# imported targets (CGAL::CGAL, vtkCGALAlgorithm, vtkCGALPMP, ...) are inherited
# here, so they are not searched for again.

# vespa is linked statically, so the CLI executables carry no co-located
# third-party shared libraries. Set an $ORIGIN RPATH on Linux only (Windows has
# no RPATH concept; on macOS the self-contained binary resolves without it).
if(UNIX AND NOT APPLE)
  set(CMAKE_INSTALL_RPATH "$ORIGIN")
  set(CMAKE_BUILD_WITH_INSTALL_RPATH "$ORIGIN")
endif()

# vespaBooleanOperation additionally repairs its inputs into closed 2-manifolds
# before the CGAL corefinement, converting the mesh to a CGAL polygon soup and
# back through vtkPolyData/vtkCellArray/vtkPoints (VTK::CommonDataModel).
#
# CommonDataModel is not one of Slicer's requested VTK components, so re-run
# find_package with Slicer's full component set plus CommonDataModel: this
# rebuilds ${VTK_LIBRARIES} as that superset, adding the CommonDataModel target
# to the list every CLI below links against.
find_package(VTK COMPONENTS ${Slicer_VTK_COMPONENTS} CommonDataModel REQUIRED)

# EXECUTABLE_ONLY is a GPL-compliance requirement, not just a packaging choice:
# a shared-library CLI is loaded and run inside the host Slicer process, whereas
# an executable CLI always runs as a separate process communicating through
# files and command-line arguments ("mere aggregation"), which keeps the GPL
# CGAL/VESPA code out of the calling application's process.
SEMMacroBuildCLI(
  NAME vespaBooleanOperation
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME vespaAlphaWrapping
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME vespaPatchFilling
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME vespaIsotropicRemesher
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME vespaMeshSubdivision
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME vespaShapeSmoothing
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )
