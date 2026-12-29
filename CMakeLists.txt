cmake_minimum_required(VERSION 3.16)

project(conducteo-gpl)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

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

# Everything except main.cpp, shared by conducteo and conducteo-tests.
list(REMOVE_ITEM sources "${CMAKE_SOURCE_DIR}/src/main.cpp")

add_library(conducteo-core OBJECT ${CONDUCTEO_LIBS_HEADERS} ${CONDUCTEO_LIBS_SOURCES} ${sources} ${headers} ${CONDUCTEO_TINYXML_SOURCES} ${CONDUCTEO_DXFLIB_SOURCES})

target_link_libraries(conducteo-core PUBLIC Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::Svg ${CONDUCTEO_LIBZIP_LIBRARIES} ${CONDUCTEO_TINYXML_LIBRARIES} ${CONDUCTEO_DXFLIB_LIBRARIES} ${CONDUCTEO_EIGEN_LIBRARIES} ${CONDUCTEO_JSON_LIBRARIES} ${CONDUCTEO_ZLIB_LIBRARIES} ${CONDUCTEO_OS_SPECIFIC_LIBRARIES})

qt_add_executable(conducteo MACOSX_BUNDLE src/main.cpp ${MACOSXResources} ${rccs} ${CONDUCTEO_OS_SPECIFIC_SOURCES})
target_link_libraries(conducteo PRIVATE conducteo-core)

# Tests.
enable_testing()
add_executable(conducteo-tests validations/main.cpp)
target_link_libraries(conducteo-tests PRIVATE conducteo-core)
add_test(NAME conducteo-tests COMMAND conducteo-tests)

add_executable(conducteo-benchmark tests/benchmark.cpp)
target_link_libraries(conducteo-benchmark PRIVATE conducteo-core)

include(cmake/Installers.cmake)

