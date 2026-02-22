cmake_minimum_required(VERSION 3.16)
project(match3 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(/opt/homebrew/include)
link_directories(/opt/homebrew/lib)
link_libraries(raylib)

# Collect source files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
  src/*.cpp
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Add include directories if needed
target_include_directories(${PROJECT_NAME}
  PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

# Uncomment and adjust if you need external libraries
# find_package(SomeLib REQUIRED)
# target_link_libraries(${PROJECT_NAME} PRIVATE SomeLib)