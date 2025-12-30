cmake_minimum_required(VERSION 3.16)
project(nse_feed_handler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-O3 -Wall")

include_directories(src)

add_executable(exchange
    src/server/exchange_simulator.cpp
)

add_executable(client
    src/client/feed_handler.cpp
)
