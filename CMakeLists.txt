cmake_minimum_required(VERSION 3.15)
project(SocialNetSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SocialNetSimulator
    src/main.cpp
    src/socialnet.cpp
    src/socialnet.h
    src/user.cpp
    src/user.h
    src/post.cpp
    src/post.h
)
