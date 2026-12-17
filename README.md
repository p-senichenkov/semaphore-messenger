# Semaphore messenger

## Dependencies

- For core library: **Linux**
- For building: **CMake 3.27+**, any generator (e. g. **Make**) and C++20 toolchain
- For CLI: **Boost::program_options** 1.70+
- For TUI: **ncurses** with wide-character support

## Building

### Install dependencies

If you are building CLI (*it's enabled by default*), install Boost::program_options. You have two options:
- Install Boost::program_options **development package** with your favourite package manager (`libboost-program-options-dev` on Debian and Ubuntu).
- Build Boost from source following the [official guide](https://www.boost.org/doc/user-guide/getting-started.html#from-source). Make sure to point `BOOST_ROOT` environemnt variable to your installation in this case.

If you are building TUI (*it's enabled by default*), make sure that `ncurses` **development headers** are installed.
Apt calls it `libncurses-dev`.

### Build

Build using CMake and your favourite generator. For `make`:
```shell
cmake -B build . && cmake --build build
```

### Build options

To list build options:
```shell
cmake -LH -N build
```

Useful options (add them to the `cmake -B build .` command):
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
