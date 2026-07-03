cmake_minimum_required(VERSION 4.2)

project(
    cppPreparation
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(ENABLE_ASAN_UBSAN "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(ENABLE_TSAN "Enable ThreadSanitizer" OFF)

if(ENABLE_ASAN_UBSAN AND ENABLE_TSAN)
    message(FATAL_ERROR
        "ASan/UBSan and TSan must be used in separate builds."
    )
endif()
add_library(projectWarnings INTERFACE)

target_compile_options(
    projectWarnings
    INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
)

add_library(projectSanitizers INTERFACE)
if(ENABLE_ASAN_UBSAN)
    target_compile_options(
        projectSanitizers
        INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
    )

    target_link_options(
        projectSanitizers
        INTERFACE
            -fsanitize=address,undefined
    )
endif()

if(ENABLE_TSAN)
    target_compile_options(
        projectSanitizers
        INTERFACE
            -fsanitize=thread
            -fno-omit-frame-pointer
    )

    target_link_options(
        projectSanitizers
        INTERFACE
            -fsanitize=thread
    )
endif()
function(add_preparation_executable target source)
    add_executable(${target} ${source})

    target_link_libraries(
        ${target}
        PRIVATE
            projectWarnings
            projectSanitizers
    )
endfunction()


add_preparation_executable(
    marketDataMonitor
    main.cpp
)
