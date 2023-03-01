message(STATUS "Boost superbuild")

if(NOT DEFINED Boost_INCLUDE_DIR)
    FetchContent_Declare(
        vespa-boost
        URL http://sourceforge.net/projects/boost/files/boost/1.70.0/boost_1_70_0.zip
        URL_MD5 a110ebd91a3d2c34c72ace09c92ae50b
    )

    set(Boost_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/vespa-boost-src)
    list(APPEND vespa_cli_deps "vespa-boost")
endif()
