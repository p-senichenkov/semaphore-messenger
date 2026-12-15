# Semaphore messenger

## Dependencies

- For core library: **Linux**
- For CLI: **Boost::program_options** 1.70+
- For TUI: **ncurses** with wide-character support

## Building

Build using CMake and your favourite generator. For `make`:
```shell
cmake -B build . && cmake --build build
```

### Build options

To list build options:
```shell
cmake -LH
```

Useful options:
- `-DMSG_BUILD_CLI=Off` -- don't build CLI
- `-DMSG_BUILD_TUI=Off` -- don't build TUI
- `-DMSG_BUILD_TESTS=Off` -- don't build unit-tests

### Running tests

To run unit-tests:
```shell
ctest --test-dir build
```
If you don't want to use `ctest`, you can run `build/tests/test_*` executables manually.

## Running

### CLI

To run CLI:

In first terminal window:
```shell
build/cli/semaphore-messenger_cli
```
It will print its PID. Then, in second terminal window:
```shell
build/cli/semaphore-messenger_cli --master-pid <master PID>
```

### TUI

To run TUI:

In first terminal window:
```shell
build/tui/semaphore-messenger_tui
```
It will show a popup with its PID. Then, in second terminal window:
```shell
build/tui/semaphore-messenger_tui <master PID>
```
