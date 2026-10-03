cmake_minimum_required(VERSION 3.16)
project(ReinoCoreTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(reino_core_tests
    Tests/test_realm_core.cpp
    Source/ReinoDigitalP0/Core/RealmCore.cpp
)

target_include_directories(reino_core_tests PRIVATE Source/ReinoDigitalP0/Core)
