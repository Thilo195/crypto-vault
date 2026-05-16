cmake_minimum_required(VERSION 3.10)
project(CryptoVault VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(crypto_vault src/main.cpp)

target_link_libraries(crypto_vault PRIVATE sodium)