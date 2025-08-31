cmake_minimum_required(VERSION 3.10)
project(genealogy)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_path(CROW_INCLUDE_DIR crow.h)
if(NOT CROW_INCLUDE_DIR)
    message(FATAL_ERROR "Could not find crow.h. Please install Crow or set CROW_INCLUDE_DIR.")
endif()
include_directories(${CROW_INCLUDE_DIR})

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_custom_target(frontend_build ALL
    COMMAND npm install
    COMMAND npm run build
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/frontend
)

add_custom_command(TARGET frontend_build POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/frontend/dist
    ${CMAKE_SOURCE_DIR}/public
)


add_executable(genealogy
    src/main.cpp
    src/data_manager.cpp
    src/api.cpp
    src/static.cpp
)
add_dependencies(genealogy frontend_build)

target_include_directories(genealogy PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(genealogy PRIVATE Threads::Threads sqlite3)
