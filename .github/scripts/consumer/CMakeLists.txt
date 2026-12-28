cmake_minimum_required(VERSION 3.25...4.0)

# Out-of-tree consumer of the installed package: find_package() only, no
# add_subdirectory of the library. Driven by .github/scripts/check_build.py.
project(myproject_consumer LANGUAGES CXX)

find_package(myproject REQUIRED CONFIG)

# Import again with fmt lookup disabled to check reuse of existing targets.
set(CMAKE_DISABLE_FIND_PACKAGE_fmt ON)
find_package(myproject REQUIRED CONFIG)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE myproject::myproject)

enable_testing()
add_test(NAME consumer.smoke COMMAND consumer)

# Use the installed library's directory, including its installed dependencies.
# CTest handles native path separators and multi-config executable locations.
if(WIN32)
    set(_runtime_path PATH)
elseif(APPLE)
    set(_runtime_path DYLD_LIBRARY_PATH)
else()
    set(_runtime_path LD_LIBRARY_PATH)
endif()
set_tests_properties(consumer.smoke PROPERTIES
    ENVIRONMENT_MODIFICATION "${_runtime_path}=path_list_prepend:$<TARGET_FILE_DIR:myproject::myproject>"
)
