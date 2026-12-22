# Bundled dependencies by default on Windows and macOS.
if(WIN32 OR APPLE)
    set(CONDUCTEO_BUNDLED_DEPS_DEFAULT ON)
else()
    set(CONDUCTEO_BUNDLED_DEPS_DEFAULT OFF)
endif()

option(CONDUCTEO_USE_BUNDLED_DEPS "Use bundled third-party dependencies" ${CONDUCTEO_BUNDLED_DEPS_DEFAULT})

# Qt 6 is always an external dependency.
find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui PrintSupport Svg)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

if(CONDUCTEO_USE_BUNDLED_DEPS)
    # Embed headers.
    include_directories(${CMAKE_SOURCE_DIR}/deps/eigen3)
    include_directories(${CMAKE_SOURCE_DIR}/deps/nlohmann-json)
    include_directories(${CMAKE_SOURCE_DIR}/deps/tinyxml/include)
    include_directories(${CMAKE_SOURCE_DIR}/deps/dxflib/include)
    
    # Embed sources.
    file(GLOB_RECURSE CONDUCTEO_TINYXML_SOURCES "${CMAKE_SOURCE_DIR}/deps/tinyxml/*.cpp")
    file(GLOB_RECURSE CONDUCTEO_DXFLIB_SOURCES "${CMAKE_SOURCE_DIR}/deps/dxflib/*.cpp")
    
    # Zlib with CMake.
    set(ZLIB_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(ZLIB_BUILD_STATIC ON CACHE BOOL "" FORCE)
    set(ZLIB_BUILD_TESTING OFF CACHE BOOL "" FORCE)
    set(ZLIB_BUILD_PUFF OFF CACHE BOOL "" FORCE)
    set(ZLIB_INSTALL OFF CACHE BOOL "" FORCE)
    add_subdirectory("${CMAKE_SOURCE_DIR}/deps/zlib" "${CMAKE_BINARY_DIR}/deps/zlib")
	
	if(NOT TARGET ZLIB::ZLIB)
		add_library(ZLIB::ZLIB ALIAS zlibstatic)
	endif()
	
	set(ZLIB_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/zlib/include" "${CMAKE_CURRENT_BINARY_DIR}/deps/zlib" CACHE PATH "Zlib include dir" FORCE)
	set(ZLIB_LIBRARY ZLIB::ZLIB CACHE STRING "Zlib library" FORCE)	
    
    # libzip with CMake.
    set(ENABLE_BZIP2 OFF CACHE BOOL "" FORCE)
    set(ENABLE_LZMA OFF CACHE BOOL "" FORCE)
    set(ENABLE_ZSTD OFF CACHE BOOL "" FORCE)
    set(ENABLE_COMMONCRYPTO OFF CACHE BOOL "" FORCE)
    set(ENABLE_GNUTLS OFF CACHE BOOL "" FORCE)
    set(ENABLE_OPENSSL OFF CACHE BOOL "" FORCE)
    set(ENABLE_WINDOWS_CRYPTO OFF CACHE BOOL "" FORCE)
    set(ENABLE_COVERAGE OFF CACHE BOOL "" FORCE)
    set(ENABLE_FDOPEN OFF CACHE BOOL "" FORCE)
    set(ENABLE_HARDENING OFF CACHE BOOL "" FORCE)
    set(ENABLE_READLINE OFF CACHE BOOL "" FORCE)
    set(BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    set(BUILD_REGRESS OFF CACHE BOOL "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_DOC OFF CACHE BOOL "" FORCE)
    set(LIBZIP_DO_INSTALL OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    add_subdirectory("${CMAKE_SOURCE_DIR}/deps/libzip" "${CMAKE_BINARY_DIR}/deps/libzip")
    
    set(CONDUCTEO_EIGEN_LIBRARIES "")
    set(CONDUCTEO_JSON_LIBRARIES "")
    set(CONDUCTEO_TINYXML_LIBRARIES "")
    set(CONDUCTEO_DXFLIB_LIBRARIES "")
    set(CONDUCTEO_ZLIB_LIBRARIES zlibstatic)
    set(CONDUCTEO_LIBZIP_LIBRARIES zip)
else()
    find_path(DXFLIB_INCLUDE_DIR NAMES dl_dxf.h PATH_SUFFIXES dxflib)
    find_library(DXFLIB_LIBRARY NAMES dxflib)
    if (NOT DXFLIB_INCLUDE_DIR OR NOT DXFLIB_LIBRARY)
        message(FATAL_ERROR "dxflib not found")
    endif()
    
    find_package(Eigen3 REQUIRED NO_MODULE)
    find_package(nlohmann_json REQUIRED)
    find_package(ZLIB REQUIRED)
    
    include_directories(${DXFLIB_INCLUDE_DIR})
    
    set(CONDUCTEO_TINYXML_SOURCES "")
    set(CONDUCTEO_DXFLIB_SOURCES "")
    
    set(CONDUCTEO_EIGEN_LIBRARIES Eigen3::Eigen)
    set(CONDUCTEO_JSON_LIBRARIES nlohmann_json::nlohmann_json)
    set(CONDUCTEO_TINYXML_LIBRARIES tinyxml)
    set(CONDUCTEO_DXFLIB_LIBRARIES ${DXFLIB_LIBRARY})
    set(CONDUCTEO_ZLIB_LIBRARIES ZLIB::ZLIB)
    set(CONDUCTEO_LIBZIP_LIBRARIES zip)
endif()

# OS specific.
set(CONDUCTEO_OS_SPECIFIC_LIBRARIES "")
set(CONDUCTEO_OS_SPECIFIC_SOURCES "")

if(WIN32)
    list(APPEND CONDUCTEO_OS_SPECIFIC_LIBRARIES ws2_32 ole32)
    
    # Application icon for Windows.
    list(APPEND CONDUCTEO_OS_SPECIFIC_SOURCES "${CMAKE_SOURCE_DIR}/resources/windows/converter.rc")
elseif(APPLE)
    find_library(COREFOUNDATION_LIBRARY CoreFoundation)
    
    list(APPEND CONDUCTEO_OS_SPECIFIC_LIBRARIES ${COREFOUNDATION_LIBRARY})
else()
    list(APPEND CONDUCTEO_OS_SPECIFIC_LIBRARIES uuid)
endif()

