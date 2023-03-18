set(MODULE_NAME VespaCLI)

if(NOT WIN32)
  set(CMAKE_INSTALL_RPATH "$ORIGIN")
  set(CMAKE_BUILD_WITH_INSTALL_RPATH "$ORIGIN")
endif()

SEMMacroBuildCLI(
  NAME VespaBooleanOperation
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME VespaAlphaWrapping
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME VespaPatchFilling
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME VespaIsotropicRemesher
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME VespaMeshSubdivision
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )

SEMMacroBuildCLI(
  NAME VespaShapeSmoothing
  TARGET_LIBRARIES vtkCGALAlgorithm vtkCGALPMP ${VTK_LIBRARIES}
  EXECUTABLE_ONLY
  )
