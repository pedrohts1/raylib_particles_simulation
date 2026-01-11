cmake_minimum_required(VERSION 3.27)
project(particles_life_simulation)

set(CMAKE_CXX_STANDARD 23)

# Include the command that downloads libraries
include(FetchContent)

# define a function for adding git dependencies
function(include_dependency libName gitURL gitTag)
    # setup the declare
    FetchContent_Declare(${libName}
            GIT_REPOSITORY ${gitURL}
            GIT_TAG        ${gitTag}
            GIT_SHALLOW    TRUE
            GIT_PROGRESS   TRUE
    )

    FetchContent_MakeAvailable(${libName})
endfunction()

# add raylib support
set(LIB1 raylib)
find_package(${LIB1} QUIET)
if (NOT ${LIB1}_FOUND)
    message(STATUS "Getting ${LIB1} from Github")
    include_dependency(${LIB1} https://github.com/raysan5/raylib.git master)
else()
    message(STATUS "Using local ${LIB1}")
endif()

add_executable(particles_life_simulation main.cpp
        grid.cpp
        particle.hpp
        game_system.cpp
        game_ui.cpp
        my_functions.cpp
        grid.cpp
        draw_functions.hpp
        particles.cpp
        draw_functions.cpp
)


# Directory where the file will be downloaded
set(DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/include)
# Ensure the directory exists
file(MAKE_DIRECTORY ${DOWNLOAD_DIR})
set(HEADER_URL "https://raw.githubusercontent.com/raysan5/raygui/4.0/src/raygui.h")
# Local path for the header file
set(HEADER_FILE ${DOWNLOAD_DIR}/raygui.h)
# Download the header file if not already present
if(NOT EXISTS ${HEADER_FILE})
    message(STATUS "Downloading ${HEADER_URL}")
    file(DOWNLOAD ${HEADER_URL} ${HEADER_FILE}
            STATUS DOWNLOAD_STATUS
    )
    list(GET DOWNLOAD_STATUS 0 DOWNLOAD_RESULT)
    if(NOT "${DOWNLOAD_RESULT}" STREQUAL "0")
        message(FATAL_ERROR "Failed to download ${HEADER_URL}.")
    endif()
endif()
# Add the downloaded header directory to the include path
target_include_directories(${PROJECT_NAME} PRIVATE ${DOWNLOAD_DIR})

# set the include directory
target_include_directories(particles_life_simulation PRIVATE ${raylib_INCLUDE_DIRS})

# link all libraries to the project
target_link_libraries(particles_life_simulation PRIVATE ${LIB1})
