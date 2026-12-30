vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO JularDepick/KeyCodeMaker
    REF v1.1.0
    SHA512 0
    HEAD_REF main
)

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DKCM_BUILD_TESTS=OFF
        -DKCM_BUILD_EXAMPLES=OFF
        -DKCM_BUILD_SERVER=OFF
)

vcpkg_cmake_install()

vcpkg_cmake_config_fixup(
    PACKAGE_NAME kcm
    CONFIG_PATH lib/cmake/kcm
)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")

file(INSTALL "${SOURCE_PATH}/LICENSE" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}" RENAME copyright)
