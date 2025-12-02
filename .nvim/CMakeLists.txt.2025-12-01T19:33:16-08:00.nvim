cmake_minimum_required(VERSION 3.14)

project(
  BlockChain
  VERSION 1.0
  DESCRIPTION "A12"
  LANGUAGES C)

find_package(OpenSSL REQUIRED)

file(GLOB SOURCES "src/*.c")
add_executable(blockchain ${SOURCES})

target_include_directories(blockchain PRIVATE include)

target_link_libraries(blockchain PRIVATE
  OpenSSL::Crypto
  ${CMAKE_SOURCE_DIR}/lib/libcheck-arm64.so)
