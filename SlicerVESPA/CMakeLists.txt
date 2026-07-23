find_package(SlicerExecutionModel REQUIRED)
include(${SlicerExecutionModel_USE_FILE})

# CGAL, Eigen3 and vespa were found in the top-level CMakeLists.txt; their
# imported targets (CGAL::CGAL, vtkCGALAlgorithm, vtkCGALPMP, ...) are inherited
# here, so they are not searched for again.

# vespaRepairMesh (and vespaBooleanOperation, which repairs its inputs before
# the CGAL corefinement) rebuilds meshes into closed 2-manifolds by converting
# the mesh to a CGAL polygon soup and back through
# vtkPolyData/vtkCellArray/vtkPoints (VTK::CommonDataModel).
#
# CommonDataModel is not one of Slicer's requested VTK components, so re-run
# find_package with Slicer's full component set plus CommonDataModel: this
# rebuilds ${VTK_LIBRARIES} as that superset, adding the CommonDataModel target
# to the list every CLI below links against.
find_package(VTK COMPONENTS ${Slicer_VTK_COMPONENTS} CommonDataModel REQUIRED)

SEMMacroBuildCLI(
  NAME vespaRepairMesh
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP CGAL::CGAL ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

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
