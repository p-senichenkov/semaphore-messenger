# Semaphore messenger

## Dependencies

- Linux
- For CLI: Boost::program_options 1.70+

## Building

Build using CMake and your favourite generator. For `make`:
```shell
cmake -B build . && cmake --build build
```

### Building a single target

To build a specific target (for example, CLI):
```shell
cmake --build --target <target>
```

Available targets:
- `semaphore-messenger_core` -- core library
- `semaphore-messenger_cli` -- CLI
- `test_*` targets -- unit tests

### Build options

To list build options:
```shell
cmake -LH
```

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
