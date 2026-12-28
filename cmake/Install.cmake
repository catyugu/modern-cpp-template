include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/myproject")

install(TARGETS myproject EXPORT myprojectTargets FILE_SET HEADERS)
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
    DESTINATION "${CMAKE_INSTALL_DOCDIR}")
install(FILES third_party/expected/COPYING third_party/tinyxml2/LICENSE.txt
    DESTINATION "${CMAKE_INSTALL_DOCDIR}/third_party")
install(EXPORT myprojectTargets
    NAMESPACE myproject::
    DESTINATION "${package_dir}")

get_target_property(MYPROJECT_LIBRARY_TYPE myproject TYPE)
configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/myprojectConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/myprojectConfig.cmake"
    INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/myprojectConfigVersion.cmake"
    VERSION "${MYPROJECT_VERSION}"
    COMPATIBILITY "${MYPROJECT_VERSION_COMPATIBILITY}")
install(FILES
    "${PROJECT_BINARY_DIR}/myprojectConfig.cmake"
    "${PROJECT_BINARY_DIR}/myprojectConfigVersion.cmake"
    DESTINATION "${package_dir}")
