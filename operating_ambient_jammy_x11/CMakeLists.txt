cmake_minimum_required(VERSION 3.17)
project(operating_ambient_jammy_x11 LANGUAGES CXX)

add_library(${PROJECT_NAME} SHARED _factory.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE acme apex aura node_jammy_x11)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)

add_library(static_${PROJECT_NAME} STATIC _factory.cpp)
target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)
target_link_libraries(static_${PROJECT_NAME} PRIVATE static_acme static_node_jammy_x11)
