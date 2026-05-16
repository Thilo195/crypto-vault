cmake_minimum_required(VERSION 3.10)
project(CryptoVault VERSION 1.0)

# Wir fordern explizit C++20 an
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Unser Executable bauen
add_executable(crypto_vault src/main.cpp)

# Libsodium verlinken (unter Ubuntu extrem einfach!)
target_link_libraries(crypto_vault PRIVATE sodium)