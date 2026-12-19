cmake_minimum_required(VERSION 3.20)
project(nl_reconstruction LANGUAGES CXX)

# Only the portable JSON reader is exposed as a linkable library.
# The other modules are analytical fragments checked as translation units.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(json_reader STATIC
    src/nlohmann/detail/input/json_lexer.cpp
    src/nlohmann/detail/input/json_document.cpp
    src/nlohmann/detail/json_storage.cpp
    src/nlohmann/detail/json_array_growth.cpp
    src/nlohmann/detail/json_diagnostics.cpp
    src/nlohmann/detail/input/json_callbacks.cpp
    src/nlohmann/detail/iterators/json_iterators.cpp
    src/nlohmann/detail/input/json_events.cpp
)
target_include_directories(json_reader PUBLIC headers)

add_library(model_checks OBJECT
    src/checksums/crc32.cpp
    src/checksums/sha256_transform.cpp
    src/cryptopp/base_encoding.cpp
    src/cryptopp/buffered_filter.cpp
    src/cryptopp/crypto_buffers.cpp
    src/cryptopp/crypto_channels.cpp
    src/cryptopp/crypto_parameters.cpp
    src/cryptopp/hash_blocks.cpp
    src/cryptopp/integer_input.cpp
    src/neverlose/entry_point.cpp
    src/neverlose/lua/lua_references.cpp
    src/neverlose/network/auth_serial.cpp
    src/neverlose/network/lua_query.cpp
    src/neverlose/network/protocol.cpp
    src/neverlose/network/requestor.cpp
    src/neverlose/network/requestor_arguments.cpp
    src/neverlose/network/requestor_send.cpp
    src/neverlose/network/ws_client.cpp
    src/neverlose/render_targets.cpp
    src/nlohmann/detail/input/binary_json.cpp
    src/nlohmann/detail/input/binary_numbers.cpp
    src/nlohmann/detail/input/cbor_reader.cpp
    src/nlohmann/detail/input/json_token_parser.cpp
    src/nlohmann/detail/input/ubjson_reader.cpp
    src/nlohmann/detail/output/json_text.cpp
    src/nlohmann/json_values.cpp
    src/runtime/buffer_allocation.cpp
    src/runtime/runtime_exceptions.cpp
    src/runtime/runtime_storage.cpp
    src/runtime/streams/console_output.cpp
    src/runtime/streams/stream_lifetime.cpp
    src/runtime/streams/stream_output.cpp
    src/websocketpp/transport/asio/async_callbacks.cpp
)
target_include_directories(model_checks PRIVATE headers)

# Keep the visual hierarchy of C++ sources in IDEs that support source groups.
get_target_property(reader_sources json_reader SOURCES)
get_target_property(other_sources model_checks SOURCES)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "src"
             FILES ${reader_sources} ${other_sources})

include(CTest)
if(BUILD_TESTING)
    add_executable(reader_example tests/reader_example.cc)
    target_link_libraries(reader_example PRIVATE json_reader)
    if(NOT CMAKE_CROSSCOMPILING)
        add_test(NAME reader_example COMMAND reader_example)
    endif()
    find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(NAME verify_map COMMAND "${Python3_EXECUTABLE}" -B
                 "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_map.py")
        if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT CMAKE_CROSSCOMPILING)
            add_test(NAME verify_json COMMAND "${Python3_EXECUTABLE}" -B
                     "${CMAKE_CURRENT_SOURCE_DIR}/tests/verify_json.py")
            set_tests_properties(verify_json PROPERTIES ENVIRONMENT "CXX=${CMAKE_CXX_COMPILER}")
        endif()
    endif()
endif()
