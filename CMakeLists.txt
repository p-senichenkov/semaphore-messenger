cmake_minimum_required(VERSION 3.27)

project(semaphore-messenger LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CMAKE_SKIP_INSTALL_RULES ON)

set(MSG_LOG_LEVEL "INFO" CACHE STRING "Possible values: DEBUG, INFO")
if("${MSG_LOG_LEVEL}" STREQUAL "")
  message(FATAL_ERROR
    "MSG_LOG_LEVEL is empty. Set it with -DMSG_LOG_LEVEL=INFO or -DMSG_LOG_LEVEL=DEBUG.")
endif()

option(MSG_BUILD_CLI "Build CLI" ON)
option(MSG_BUILD_TUI "Build TUI" ON)
option(MSG_BUILD_TESTS "Build unit-tests" ON)

include_directories(".")

add_subdirectory(lib)

if(MSG_BUILD_CLI)
  add_subdirectory(cli)
endif()

if(MSG_BUILD_TUI)
  add_subdirectory(tui)
endif()

if(MSG_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
