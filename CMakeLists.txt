cmake_minimum_required(VERSION 3.16)

project(conducteo-gpl)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(cmake/Version.cmake)
include(cmake/Dependencies.cmake)
include(cmake/Libraries.cmake)

include_directories("include")

set(rccs "${CMAKE_SOURCE_DIR}/resources/resources.qrc")
file(GLOB_RECURSE headers "${CMAKE_SOURCE_DIR}/include/*.h")
file(GLOB_RECURSE sources "${CMAKE_SOURCE_DIR}/src/*.cpp")

# Apple bundle must be set before qt_add_executable() call.
if (APPLE)
    include(${CMAKE_SOURCE_DIR}/cmake/macos/MacInstaller.cmake)
endif()

qt_add_executable(conducteo MACOSX_BUNDLE ${MACOSXResources} ${CONDUCTEO_LIBS_HEADERS} ${CONDUCTEO_LIBS_SOURCES} ${sources} ${headers} ${rccs} ${CONDUCTEO_TINYXML_SOURCES} ${CONDUCTEO_DXFLIB_SOURCES} ${CONDUCTEO_OS_SPECIFIC_SOURCES})

target_link_libraries(conducteo PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::Svg ${CONDUCTEO_LIBZIP_LIBRARIES} ${CONDUCTEO_TINYXML_LIBRARIES} ${CONDUCTEO_DXFLIB_LIBRARIES} ${CONDUCTEO_EIGEN_LIBRARIES} ${CONDUCTEO_JSON_LIBRARIES} ${CONDUCTEO_ZLIB_LIBRARIES} ${CONDUCTEO_OS_SPECIFIC_LIBRARIES})

include(cmake/Installers.cmake)

