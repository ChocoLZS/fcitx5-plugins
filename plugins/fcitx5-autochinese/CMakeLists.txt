cmake_minimum_required(VERSION 3.16)
project(fcitx5-autochinese LANGUAGES CXX)

include(GNUInstallDirs)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FCITX REQUIRED IMPORTED_TARGET Fcitx5Core>=5.1.0)

add_library(autochinese MODULE autochinese.cpp)
target_compile_features(autochinese PRIVATE cxx_std_17)
target_link_libraries(autochinese PRIVATE PkgConfig::FCITX)
target_link_options(autochinese PRIVATE -Wl,-z,defs)

# Fcitx accepts an absolute library path without the .so suffix.
configure_file(autochinese.conf.in autochinese.conf @ONLY)
install(TARGETS autochinese LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/fcitx5/autochinese)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/autochinese.conf"
        DESTINATION ${CMAKE_INSTALL_DATADIR}/fcitx5/addon)
