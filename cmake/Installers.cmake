# Windows.
if (WIN32)
    include(${CMAKE_SOURCE_DIR}/cmake/windows/WinInstaller.cmake)
endif()

# Linux Debian.
if (UNIX AND NOT APPLE)
    include(${CMAKE_SOURCE_DIR}/cmake/debian/DebianInstaller.cmake)
endif()

# Apple post-processing.
if (APPLE)
    install(TARGETS conducteo BUNDLE DESTINATION .)

    qt_generate_deploy_app_script(TARGET conducteo OUTPUT_SCRIPT deploy_script NO_UNSUPPORTED_PLATFORM_ERROR)

    install(SCRIPT ${deploy_script})
endif()

