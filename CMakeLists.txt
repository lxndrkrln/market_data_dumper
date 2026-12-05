cmake_minimum_required(VERSION 3.16)
project(market_data_dumper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(message_queue STATIC src/message_queue.cpp
        src/trade_message.hpp)
target_include_directories(message_queue PUBLIC src)
target_link_libraries(message_queue PUBLIC Threads::Threads)

add_executable(market_data_dumper
        src/main.cpp
        src/websocket_client.cpp
        src/trade_worker.cpp
        src/trade_message.hpp
)
find_package(Arrow CONFIG REQUIRED)

find_package(Boost CONFIG REQUIRED)
find_package(OpenSSL REQUIRED COMPONENTS SSL)
if(TARGET Arrow::arrow_shared)
    target_link_libraries(market_data_dumper PRIVATE Arrow::arrow_shared)
else()
    target_link_libraries(market_data_dumper PRIVATE Arrow::arrow_static)
endif()
target_link_libraries(market_data_dumper PRIVATE Boost::headers)
target_link_libraries(market_data_dumper PRIVATE message_queue)
target_link_libraries(market_data_dumper PRIVATE message_queue Boost::headers OpenSSL::SSL)

include(CTest)
if(BUILD_TESTING)
    add_executable(message_queue_test tests/message_queue_test.cpp
            src/trade_message.hpp)
    target_link_libraries(message_queue_test PRIVATE message_queue)
    add_test(NAME message_queue COMMAND message_queue_test)
    set_tests_properties(message_queue PROPERTIES TIMEOUT 5)
endif()
