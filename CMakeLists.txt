# CMakeList.txt: 顶层 CMake 项目文件，在此处执行全局配置
# 并包含子项目。
cmake_minimum_required (VERSION 3.8)

project (Chat1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)

#可执行文件输出路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

#muduo安装路径
set(MUDUO_ROOT "/home/jlx/build/release-install-cpp11")

#头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/include/server)
include_directories(${PROJECT_SOURCE_DIR}/include/server/db)
include_directories(${PROJECT_SOURCE_DIR}/include/server/model)
include_directories(${PROJECT_SOURCE_DIR}/include/server/redis)
include_directories(${PROJECT_SOURCE_DIR}/thirdparty)


#MUDUO和mysql头文件
include_directories(${MUDUO_ROOT}/include)
include_directories(/usr/include/mysql)
include_directories(/usr/local/include)

#MUDUO静态库目录
link_directories(${MUDUO_ROOT}/lib)
link_directories(/usr/local/lib)

# 包含子项目。
add_subdirectory(src)
