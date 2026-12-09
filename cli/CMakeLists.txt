find_package(Boost CONFIG REQUIRED COMPONENTS program_options)

set(NAME "${CMAKE_PROJECT_NAME}_cli")
add_executable(${NAME})
target_sources(${NAME} PRIVATE main.cpp cli.cpp options.cpp)
target_link_libraries(${NAME} PRIVATE "${CMAKE_PROJECT_NAME}_core" Boost::program_options)
