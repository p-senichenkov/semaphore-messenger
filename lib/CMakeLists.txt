find_package(Threads REQUIRED)

set(NAME "${CMAKE_PROJECT_NAME}_core")
add_library(${NAME})
target_sources(
  ${NAME}
  PRIVATE handshake/handshake.cpp system/abstract_socket.cpp
          system/semaphore_set.cpp system/shared_memory.cpp
          messenger/message_io.cpp util/async_threads.cpp)
target_compile_definitions(${NAME} PUBLIC MSG_LOG_LEVEL=${MSG_LOG_LEVEL})
target_link_libraries(${NAME} PUBLIC Threads::Threads)
