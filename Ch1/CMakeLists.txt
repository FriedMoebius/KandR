cmake_minimum_required(VERSION 3.28.0)

project(HelloWorld LANGUAGES C)

add_executable(
    HelloWorld
    main.c
)

# Use the C23 standard.
set_property(TARGET HelloWorld PROPERTY C_STANDARD 23)
set_property(TARGET HelloWorld PROPERTY C_STANDARD_REQUIRED ON)
set_property(TARGET HelloWorld PROPERTY C_EXTENSIONS OFF)