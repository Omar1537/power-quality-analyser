cmake_minimum_required(VERSION 3.20)
project(power_quality_analyser C)

# The coursework brief specifies C99
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Build the analyser executable from the three source files
add_executable(analyser
        main.c
        io.c
        waveform.c
)

# Link the math library (needed for sqrt and fabs)
# On Windows MSVC m is part of the runtime, so only link it on
# non-MSVC compilers (gcc/clang/MinGW).
if(NOT MSVC)
    target_link_libraries(analyser m)
endif()

# Turn on a sensible set of warnings so we catch problems early
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" OR CMAKE_C_COMPILER_ID STREQUAL "Clang")
    target_compile_options(analyser PRIVATE -Wall -Wextra)
elseif(MSVC)
    target_compile_options(analyser PRIVATE /W3)
endif()
