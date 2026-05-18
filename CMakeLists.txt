cmake_minimum_required(VERSION 4.2)
project(networkBuild)

set(CMAKE_CXX_STANDARD 20)


# Dependency Management
include(FetchContent)

# nlohmann/json
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# CPR (C++ Requests)
FetchContent_Declare(
    cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.14.2
)
set(CPR_ENABLE_SSL ON CACHE BOOL "Enable SSL for CPR")
set(CPR_CURL_USE_LIBPSL OFF CACHE BOOL "Disable libpsl for CPR")
FetchContent_MakeAvailable(cpr)

add_executable(networkBuild main.cpp)

target_link_libraries(networkBuild PRIVATE cpr::cpr nlohmann_json::nlohmann_json)