cmake_minimum_required(VERSION 3.31)
project(sdp_homework1)

set(CMAKE_CXX_STANDARD 20)

add_executable(sdp_homework1 main.cpp
        Token.hpp
        ExpressionQueue.hpp
        Expression.hpp
        Operator.hpp
        Variables.hpp
        ExpressionTokenizer.hpp
        ExpressionCalculator.hpp
        ExpressionProcessor.hpp)
