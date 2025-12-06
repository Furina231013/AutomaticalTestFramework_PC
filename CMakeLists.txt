cmake_minimum_required(VERSION 3.5.1)

project(AutomaticalTest)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含公共配置
include(../cmake/common.cmake)

# 设置源文件和头文件目录
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Proto文件处理
get_filename_component(cb_proto "${CMAKE_CURRENT_SOURCE_DIR}/AutomaticalTest.proto" ABSOLUTE)
get_filename_component(cb_proto_path "${cb_proto}" PATH)

# 生成Proto和gRPC代码
set(cb_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/AutomaticalTest.pb.cc")
set(cb_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/AutomaticalTest.pb.h")
set(cb_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/AutomaticalTest.grpc.pb.cc")
set(cb_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/AutomaticalTest.grpc.pb.h")

add_custom_command(
    OUTPUT "${cb_proto_srcs}" "${cb_proto_hdrs}" "${cb_grpc_srcs}" "${cb_grpc_hdrs}"
    COMMAND ${_PROTOBUF_PROTOC}
    ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
         --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
         -I "${cb_proto_path}"
         --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
         "${cb_proto}"
    DEPENDS "${cb_proto}")

# 包含目录
include_directories(
    ${INCLUDE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}  # 包含生成的proto头文件
    ./gtest_include/googletest/   # gtest头文件
)

# 设置源文件属性
set_source_files_properties(AutomaticalTest.grpc.pb.cc PROPERTIES COMPILE_FLAGS "-fpermissive")

# 创建proto库
add_library(cb_grpc_proto
    ${cb_grpc_srcs}
    ${cb_grpc_hdrs}
    ${cb_proto_srcs}
    ${cb_proto_hdrs})
    
target_link_libraries(cb_grpc_proto
    ws2_32
    ${_REFLECTION}
    ${_GRPC_GRPCPP}
    ${_PROTOBUF_LIBPROTOBUF})

# 查找gtest库
find_library(GTEST_LIB gtest
    PATHS ./gtest_lib
    REQUIRED)
find_library(GTEST_MAIN_LIB gtest_main
    PATHS ./gtest_lib
    REQUIRED)

# 定义项目源文件
set(SOURCE_FILES
    ${SOURCE_DIR}/main.cpp
    ${SOURCE_DIR}/global_environment.cpp
    ${SOURCE_DIR}/callback_server.cpp
    ${SOURCE_DIR}/distributed_test.cpp
    ${SOURCE_DIR}/test_cases.cpp
    ${SOURCE_DIR}/common.cpp
)

# 添加可执行文件
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

# 链接依赖库
target_link_libraries(${PROJECT_NAME}
    cb_grpc_proto
    ${_REFLECTION}
    ${_GRPC_GRPCPP}
    ${_PROTOBUF_LIBPROTOBUF}
    ${GTEST_MAIN_LIB}
    ${GTEST_LIB}
    pthread  # gtest需要pthread
)

# 设置目标属性（如果需要）
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# 添加测试
enable_testing()
add_test(NAME AutomaticalTest COMMAND ${PROJECT_NAME})