set(proj Boost)

# Set dependency list
set(${proj}_DEPENDENCIES "")

# Include dependent projects if any
ExternalProject_Include_Dependencies(${proj} PROJECT_VAR proj DEPENDS_VAR ${proj}_DEPENDENCIES)

if(${CMAKE_PROJECT_NAME}_USE_SYSTEM_${proj})
  unset(Boost_INCLUDE_DIR CACHE)
  set(Boost_NO_BOOST_CMAKE OFF)
  find_package(Boost 1.72 REQUIRED)
endif()

if(NOT DEFINED Boost_INCLUDE_DIR AND NOT ${CMAKE_PROJECT_NAME}_USE_SYSTEM_${proj})

  set(EP_SOURCE_DIR ${CMAKE_BINARY_DIR}/${proj})

  # Header-only usage: CGAL (with CGAL_DISABLE_GMP=ON) only needs the Boost
  # headers (Boost.Multiprecision provides the exact number types), so the
  # archive is extracted without configuring, building or installing anything.
  ExternalProject_Add(${proj}
    ${${proj}_EP_ARGS}
    URL "https://archives.boost.io/release/1.86.0/source/boost_1_86_0.tar.bz2"
    URL_HASH SHA256=1bed88e40401b2cb7a1f76d4bab499e352fa4d0c5f31c0dbae64e24d34d7513b
    DOWNLOAD_DIR ${CMAKE_BINARY_DIR}
    SOURCE_DIR ${EP_SOURCE_DIR}
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    INSTALL_COMMAND ""
    DEPENDS
      ${${proj}_DEPENDENCIES}
    )

  set(Boost_INCLUDE_DIR ${EP_SOURCE_DIR})
  # Force module-mode FindBoost so the header directory above is used even on
  # machines that have a system-wide BoostConfig.cmake installed.
  set(Boost_NO_BOOST_CMAKE ON)

else()
  ExternalProject_Add_Empty(${proj} DEPENDS ${${proj}_DEPENDENCIES})
endif()

mark_as_superbuild(VARS Boost_INCLUDE_DIR:PATH Boost_NO_BOOST_CMAKE:BOOL LABELS "FIND_PACKAGE")
