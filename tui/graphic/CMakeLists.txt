set(CURSES_NEED_NCURSES TRUE)
set(CURSES_NEED_WIDE TRUE)
find_package(Curses REQUIRED)

set(NAME "${CMAKE_PROJECT_NAME}_tui")
add_library(${NAME}
  STATIC terminal.cpp
         layouts/centered.cpp
         layouts/layout.cpp
         layouts/panel.cpp
         layouts/split.cpp
         widgets/border.cpp
         widgets/drawing.cpp
         widgets/feed.cpp
         widgets/input_box.cpp
         widgets/live_counters.cpp
         widgets/text_box.cpp
         widgets/widget.cpp)
target_include_directories(${NAME} PUBLIC ${CURSES_INCLUDE_DIRS})
target_compile_options(${NAME} PUBLIC ${CURSES_CFLAGS})
target_link_libraries(${NAME} PUBLIC ${CURSES_LIBRARIES})
