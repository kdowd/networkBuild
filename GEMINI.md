# networkBuild - Project Instructions

## Project Overview
`networkBuild` is a C++ project intended for network-related development. It uses **C++20** and the **CMake** build system. Currently, it implements a secure JSON fetch from a REST API.

### Key Technologies
- **Language:** C++20
- **Build System:** CMake (Minimum version 4.2)
- **Networking:** [CPR (C++ Requests)](https://github.com/libcpr/cpr) v1.14.2 - A modern HTTP client.
- **JSON Parsing:** [nlohmann/json](https://github.com/nlohmann/json) v3.11.3 - JSON for Modern C++.

## Building and Running

### Prerequisites
- CMake 4.2+ (Bundled with CLion at `/snap/clion/current/bin/cmake/linux/x64/bin/cmake`)
- A C++20 compatible compiler (e.g., GCC 10+)
- OpenSSL development headers.

### Build Commands
To configure and build the project:
```bash
/path/to/cmake -B cmake-build-debug -DCPR_ENABLE_SSL=ON -DCPR_CURL_USE_LIBPSL=OFF
/path/to/cmake --build cmake-build-debug
```

### Running the Application
After building, you can run the executable:
```bash
./cmake-build-debug/networkBuild
```

### Testing
- **TODO:** Implement a testing framework (e.g., GTest, Catch2). Currently, no automated tests are configured.

## Senior Engineering Standards
This project follows high-caliber C++ engineering principles. All contributions should prioritize:
- **Type Safety & Modernity:** Leverage C++26 features (e.g., `std::expected`, `std::print`, ranges) to minimize boilerplate and maximize safety.
- **Resource Management:** Strict adherence to RAII. Avoid raw pointers for ownership; use `std::unique_ptr` or `std::shared_ptr`.
- **Performance:** Optimize for cache-friendliness and minimize unnecessary allocations. Use `std::string_view` and `std::span` where appropriate.
- **Robustness:** Prefer `nodiscard`, `const`-correctness, and explicit error handling over exceptions where performance is critical.

## Agent Persona
The AI agent operates as a **Senior C++ Software Engineer**. It provides proactive architectural advice, emphasizes idiomatic code, and ensures that all implementations are production-ready, well-tested, and performant. Expect direct, technical communication focused on system integrity and long-term maintainability.

## Workspace Structure
- `main.cpp`: The entry point of the application.
- `CMakeLists.txt`: The primary CMake configuration file.
- `cmake-build-debug/`: Default build directory for IDEs like CLion.
- `.idea/`: Configuration files for JetBrains IDEs.
