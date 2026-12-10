cmake_minimum_required(VERSION 3.23)

project(BlackJackNN)

add_executable(BlackJackNN)

# link source
target_sources(BlackJackNN
 PRIVATE
  src/main.cpp
  src/BlackJack.cpp
)

# link include files
target_include_directories(BlackJackNN
 PRIVATE
 ${CMAKE_CURRENT_SOURCE_DIR}/include
 )
