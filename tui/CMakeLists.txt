add_subdirectory(graphic)

set(NAME "${CMAKE_PROJECT_NAME}_tui")
add_executable(${NAME} messenger_widgets/messenger_holder.cpp main.cpp tui.cpp)
target_link_libraries(${NAME} PRIVATE "${CMAKE_PROJECT_NAME}_core"
                                      "${CMAKE_PROJECT_NAME}_graphic")
