add_subdirectory(graphic)

set(NAME "${CMAKE_PROJECT_NAME}_tui_demo")
add_executable(${NAME} demo.cpp)
target_link_libraries(${NAME} PRIVATE "${CMAKE_PROJECT_NAME}_tui")
