set(proj vespa)

# Set dependency list
set(${proj}_DEPENDENCIES CGAL Boost Eigen3)

# Include dependent projects if any
ExternalProject_Include_Dependencies(${proj} PROJECT_VAR proj DEPENDS_VAR ${proj}_DEPENDENCIES)

if(${CMAKE_PROJECT_NAME}_USE_SYSTEM_${proj})
  unset(vespa_DIR CACHE)
  find_package(vespa REQUIRED)
endif()

if(NOT DEFINED vespa_DIR AND NOT ${CMAKE_PROJECT_NAME}_USE_SYSTEM_${proj})

  set(EP_SOURCE_DIR ${CMAKE_BINARY_DIR}/${proj})
  set(EP_BINARY_DIR ${CMAKE_BINARY_DIR}/${proj}-build)
  set(EP_INSTALL_DIR ${CMAKE_BINARY_DIR}/${proj}-install)

  ExternalProject_SetIfNotDefined(
    ${CMAKE_PROJECT_NAME}_${proj}_GIT_REPOSITORY
    "https://gitlab.kitware.com/vtk/meshing/vespa.git"
    QUIET
    )

  ExternalProject_SetIfNotDefined(
    ${CMAKE_PROJECT_NAME}_${proj}_GIT_TAG
    "1a6a956a93cc82c940f233fc35c7fc67afa332a6"
    QUIET
    )

  ExternalProject_Add(${proj}
    ${${proj}_EP_ARGS}
    GIT_REPOSITORY "${${CMAKE_PROJECT_NAME}_${proj}_GIT_REPOSITORY}"
    GIT_TAG "${${CMAKE_PROJECT_NAME}_${proj}_GIT_TAG}"
    SOURCE_DIR ${EP_SOURCE_DIR}
    BINARY_DIR ${EP_BINARY_DIR}
    INSTALL_DIR ${EP_INSTALL_DIR}
    # CGAL 6 renamed AABB_traits to AABB_traits_3.
    # Reset the tree first so re-running the patch step stays idempotent.
    PATCH_COMMAND ${GIT_EXECUTABLE} checkout -- .
    COMMAND ${GIT_EXECUTABLE} apply --ignore-whitespace
      ${CMAKE_SOURCE_DIR}/SuperBuild/vespa-cgal6-compat.patch
    CMAKE_CACHE_ARGS
      -DCMAKE_BUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}
      -DCMAKE_INSTALL_PREFIX:PATH=${EP_INSTALL_DIR}
      -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
      -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
      -DCMAKE_CXX_STANDARD:STRING=17
      # Static vespa modules: the CLI executable is self-contained, no extra
      # shared libraries to package.
      -DBUILD_SHARED_LIBS:BOOL=OFF
      -DFORCE_STATIC_MODULES:BOOL=ON
      -DCMAKE_POSITION_INDEPENDENT_CODE:BOOL=ON
      -DBUILD_PYTHON_WRAPPERS:BOOL=OFF
      -DVESPA_BUILD_PV_PLUGIN:BOOL=OFF
      -DBUILD_TESTING:BOOL=OFF
      -DVTK_DIR:PATH=${VTK_DIR}
      -DCGAL_DIR:PATH=${CGAL_DIR}
      -DCGAL_DISABLE_GMP:BOOL=ON
      -DBoost_INCLUDE_DIR:PATH=${Boost_INCLUDE_DIR}
      -DBoost_NO_BOOST_CMAKE:BOOL=${Boost_NO_BOOST_CMAKE}
      -DEigen3_DIR:PATH=${Eigen3_DIR}
    DEPENDS
      ${${proj}_DEPENDENCIES}
    )

  set(vespa_DIR ${EP_INSTALL_DIR}/lib/cmake/vespa)

else()
  ExternalProject_Add_Empty(${proj} DEPENDS ${${proj}_DEPENDENCIES})
endif()

mark_as_superbuild(VARS vespa_DIR:PATH LABELS "FIND_PACKAGE")
