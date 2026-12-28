option(MYPROJECT_UPDATE_SUBMODULES "Initialize missing Git submodules" ${PROJECT_IS_TOP_LEVEL})

function(myproject_require_submodule name file)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${name}/${file}")
        return()
    endif()

    if(MYPROJECT_UPDATE_SUBMODULES AND EXISTS "${PROJECT_SOURCE_DIR}/.git"
       AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${name}/.git")
        find_package(Git REQUIRED)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive --checkout -- "${name}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            COMMAND_ERROR_IS_FATAL ANY)
    endif()

    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${name}/${file}")
        message(FATAL_ERROR "Missing third_party/${name}/${file}. Run git submodule update --init --recursive")
    endif()
endfunction()

# Keep these defaults local to the vendored targets.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

myproject_require_submodule(expected include/tl/expected.hpp)
add_library(myproject_expected INTERFACE)
target_include_directories(myproject_expected SYSTEM INTERFACE expected/include)

myproject_require_submodule(tinyxml2 tinyxml2.cpp)
add_library(myproject_tinyxml2 OBJECT tinyxml2/tinyxml2.cpp)
target_include_directories(myproject_tinyxml2 SYSTEM PUBLIC tinyxml2)

target_link_libraries(myproject PRIVATE
    $<BUILD_INTERFACE:myproject_expected>
    $<BUILD_INTERFACE:myproject_tinyxml2>
)
