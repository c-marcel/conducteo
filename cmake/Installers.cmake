# Windows.
if (WIN32)
    include(${CMAKE_SOURCE_DIR}/windows/WinInstaller.cmake)
endif()

# Linux Debian.
if (UNIX AND NOT APPLE)
    include(${CMAKE_SOURCE_DIR}/debian/DebianInstaller.cmake)
endif()

