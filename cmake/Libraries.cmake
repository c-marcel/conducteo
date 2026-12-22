# Headers.
include_directories(${CMAKE_SOURCE_DIR}/libs/buttons-tab/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/docx/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/dxf/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/linguist/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/lists/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/log/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/local-data/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/model-viewer/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/mouse/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/states/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/themed-icons/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/string/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/surface-results/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/temperature/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/volume-infos/include)
include_directories(${CMAKE_SOURCE_DIR}/libs/xml-parser/include)

# Sources.
file(GLOB_RECURSE CONDUCTEO_LIBS_HEADERS "${CMAKE_SOURCE_DIR}/libs/*.h")
file(GLOB_RECURSE CONDUCTEO_LIBS_SOURCES "${CMAKE_SOURCE_DIR}/libs/*.c*")
                  
