# Contributing

Bug reports, fixes and new data structures are all welcome. For anything larger than a small fix, please open an issue first so we can agree on the approach.

## Set up

You need CMake 3.16+ and a C++17 compiler.

```sh
git clone https://github.com/Nihar-Shah2001/DSA-Library.git
cd DSA-Library
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
cmake --build build --parallel
ctest --test-dir build --output-on-failure --parallel 4
```

The sanitizer flags are for GCC and Clang. Leave them out with MSVC.

To lint, install the pinned tools once, then run the script:

```sh
python3 -m venv .venv
source .venv/bin/activate
pip install -r scripts/requirements-lint.txt

scripts/lint.sh          # check formatting and run clang-tidy
scripts/lint.sh --fix    # reformat first
```

## Code conventions

- **Style:** plain structs and free functions, in the same style as the existing headers. `clang-format` settles the layout.
- **Implement it here:** the point of the library is to show how each structure works, so don't wrap an STL container that does the same job. Small helpers such as `std::vector<bool>` for visited flags are fine.
- **Headers:** every header works when included on its own. Mark functions `inline`, and never put `using namespace` in a header.
- **Errors:** throw instead of printing a message or returning a special value.
  - `std::out_of_range`: a bad index, or reading from an empty structure
  - `std::invalid_argument`: bad sizes or mismatched dimensions
  - `std::runtime_error`: unreadable input
- **Memory:** every structure has a `destroy()` that frees it and sets the pointer to null.
- **Comments:** say what a function does, whether its indices start at 0 or 1, and what it throws.

## Add a data structure

1. Create the header in `include/dsa/linear/`, `nonlinear/` or `math/`.
2. Include it in `include/dsa/dsa.h`.
3. Add a test at the matching path, such as `tests/linear/DequeTest.cpp`, and list it in `tests/CMakeLists.txt`.
4. Add a row to the table in `README.md`.

Tests use the helpers in `tests/check.h`: `CHECK`, `CHECK_THROWS`, and `run` to capture printed output. Cover the empty structure, the first and last elements, and each error.

## Open a pull request

1. Branch from `master`.
2. For a bug fix, add a test that fails without it.
3. Make sure the tests and `scripts/lint.sh` pass.
4. Add a line to `CHANGELOG.md` if users of the library would notice the change.

CI runs the tests on Linux, macOS and Windows, plus the linter. By contributing, you agree that your work is released under the [MIT License](LICENSE).
