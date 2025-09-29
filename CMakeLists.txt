cmake_minimum_required(VERSION 3.20)

project(oxyzen)

set(CMAKE_CXX_STANDARD 20)

add_executable(oxy src/main.cpp
        src/Tokenizer/Tokenization.h
)