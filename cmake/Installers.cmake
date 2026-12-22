# Windows.
if (WIN32)
    include(${CMAKE_SOURCE_DIR}/cmake/windows/WinInstaller.cmake)
endif()

# Linux Debian.
if (UNIX AND NOT APPLE)
    include(${CMAKE_SOURCE_DIR}/cmake/debian/DebianInstaller.cmake)
endif()

