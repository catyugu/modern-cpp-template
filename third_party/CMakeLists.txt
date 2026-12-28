# Keep these defaults local to the vendored targets.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

function(myproject_vendor name include_dir)
    foreach(path IN ITEMS "${include_dir}" ${ARGN})
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${path}")
            message(FATAL_ERROR "Missing ${path}. Run git submodule update --init --recursive")
        endif()
    endforeach()

    if(ARGN)
        add_library(myproject_${name} OBJECT ${ARGN})
        target_include_directories(myproject_${name} SYSTEM PUBLIC "${include_dir}")
    else()
        add_library(myproject_${name} INTERFACE)
        target_include_directories(myproject_${name} SYSTEM INTERFACE "${include_dir}")
    endif()
    target_link_libraries(myproject PRIVATE "$<BUILD_INTERFACE:myproject_${name}>")
endfunction()

myproject_vendor(expected expected/include)
myproject_vendor(tinyxml2 tinyxml2 tinyxml2/tinyxml2.cpp)
