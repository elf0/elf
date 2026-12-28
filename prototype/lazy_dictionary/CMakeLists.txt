cmake_minimum_required(VERSION 3.16)
project(elf_lazy_dictionary LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(elf_lazy_dictionary src/lazy_dictionary.cpp src/reliable_sync.cpp src/durable_store.cpp)
target_include_directories(elf_lazy_dictionary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(elf_lazy_dictionary PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lazy_dictionary_tests tests/test_lazy_dictionary.cpp)
target_link_libraries(lazy_dictionary_tests PRIVATE elf_lazy_dictionary)
target_compile_options(lazy_dictionary_tests PRIVATE -Wall -Wextra -Wpedantic)

add_executable(reliable_sync_tests tests/test_reliable_sync.cpp)
target_link_libraries(reliable_sync_tests PRIVATE elf_lazy_dictionary)
target_compile_options(reliable_sync_tests PRIVATE -Wall -Wextra -Wpedantic)

add_executable(durable_store_tests tests/test_durable_store.cpp)
target_link_libraries(durable_store_tests PRIVATE elf_lazy_dictionary)
target_compile_options(durable_store_tests PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_test(NAME lazy_dictionary_tests COMMAND lazy_dictionary_tests)
add_test(NAME reliable_sync_tests COMMAND reliable_sync_tests)
add_test(NAME durable_store_tests COMMAND durable_store_tests)

add_executable(lazy_dictionary_simulator examples/simulator.cpp)
target_link_libraries(lazy_dictionary_simulator PRIVATE elf_lazy_dictionary)

add_executable(reliable_sync_simulator examples/reliable_sync_simulator.cpp)
target_link_libraries(reliable_sync_simulator PRIVATE elf_lazy_dictionary)
target_compile_options(reliable_sync_simulator PRIVATE -Wall -Wextra -Wpedantic)
