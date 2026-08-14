cmake_minimum_required(VERSION 3.31.8)
project(chat_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (CMAKE_GNU_COMPILER_FRONTEND_VARIANT)
  target_compile_options(MyApp PRIVATE -Wall -Werror)
endif()

# Client & Server source.
add_subdirectory(src)

target_sources(server
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
)

target_sources(client
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
)
