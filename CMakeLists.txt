cmake_minimum_required(VERSION 3.28.6)
project(C__)

set(CMAKE_CXX_STANDARD 17)

add_executable(C__ main.cpp
        测试代码.cpp)

# 只把简单工厂模式的文件编译成独立的 exe
add_executable(FactoryPattern "简单工厂模式.cpp")
# 只把策略模式的文件编译成独立的 exe
add_executable(StrategyPattern "策略模式.cpp")

add_executable(DecorationPattern "装饰模式.cpp")

add_executable(ProxyPattern "代理模式.cpp")

add_executable(FactoryMethodPattern "工厂方法模式.cpp")

add_executable(YuanPattern "原型模式.cpp")