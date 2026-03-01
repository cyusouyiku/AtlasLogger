# 文件切割测试
cmake_minimum_required(VERSION 3.10)
project(LogAnalyzer)

# 文件切割测试
add_executable(test_FileCutter
    tests/test_FileCutter.cpp
    src/FileCutter.cpp
)
target_link_libraries(test_FileCutter)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置编译选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# 包含头文件目录
include_directories(include)

# 添加日志解析器库
add_library(logparser
    src/LogParser.cpp
)

# 添加统计聚合器库
add_library(stataggregator
    src/StatAggregator.cpp
)

# 异常检测库
add_library(anomalydetector
    src/AnomalyDetector.cpp
)

add_library(isolationforest
    src/IsolationForest.cpp
)

# 可选测试（当前仓库不存在对应源码，先禁用）
# add_executable(test_LogParser tests/test_LogParser.cpp)
# add_executable(test_StatAggregator tests/test_StatAggregator.cpp)
# target_link_libraries(test_LogParser logparser)
# target_link_libraries(test_StatAggregator logparser stataggregator)

# 演示可执行文件：异常检测
add_executable(demo_anomaly
    src/main_anomaly_demo.cpp
)
target_link_libraries(demo_anomaly logparser stataggregator anomalydetector isolationforest)

# 设置输出目录
# 测试输出目录
# set_target_properties(test_LogParser PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# set_target_properties(test_StatAggregator PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set_target_properties(demo_anomaly PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 如果使用Xcode生成器，设置一些特定的配置
if(CMAKE_GENERATOR STREQUAL "Xcode")
    set_target_properties(test_LogParser PROPERTIES
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER com.loganalyzer.test
    )
endif()

# 创建数据目录的符号链接到构建目录（用于测试）
if(NOT EXISTS ${CMAKE_BINARY_DIR}/data)
    file(CREATE_LINK
        ${CMAKE_SOURCE_DIR}/data
        ${CMAKE_BINARY_DIR}/data
        SYMBOLIC
    )
endif()



