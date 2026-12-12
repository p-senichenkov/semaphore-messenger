add_subdirectory(graphic)

set(NAME "${CMAKE_PROJECT_NAME}_tui_demo")
add_executable(${NAME} demo.cpp)
target_link_libraries(${NAME} PRIVATE "${CMAKE_PROJECT_NAME}_graphic")

# set(NAME "${CMAKE_PROJECT_NAME}_tui")
# add_executable(${NAME})
# target_link_libraries(${NAME} PRIVATE "${CMAKE_PROJECT_NAME}_core"
#                                       "${CMAKE_PROJECT_NAME}_graphic")
