if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/expected/include/tl/expected.hpp"
   OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tinyxml2/tinyxml2.cpp")
    message(FATAL_ERROR "Missing dependencies. Run git submodule update --init --recursive")
endif()

add_library(myproject_expected INTERFACE)
target_include_directories(myproject_expected SYSTEM INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/expected/include")

# Embed the object in both static and shared builds.
add_library(myproject_tinyxml2 OBJECT tinyxml2/tinyxml2.cpp)
target_include_directories(myproject_tinyxml2 SYSTEM PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/tinyxml2")
set_target_properties(myproject_tinyxml2 PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
