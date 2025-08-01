cmake_minimum_required(VERSION 3.10)
project(mysql_pool)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS "-Wall -Wextra -Werror -pthread -g")
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 源文件
set(SOURCES 
    src/Connection.cpp
    src/main.cpp
    src/CommonConnectionPool.cpp
)

add_executable(mysql_pool ${SOURCES})

# 查找并链接 MySQL 客户端库
find_package(PkgConfig REQUIRED)
pkg_check_modules(MYSQLCLIENT REQUIRED mysqlclient)

target_link_libraries(mysql_pool ${MYSQLCLIENT_LIBRARIES})
target_include_directories(mysql_pool PRIVATE ${MYSQLCLIENT_INCLUDE_DIRS})
target_compile_options(mysql_pool PRIVATE ${MYSQLCLIENT_CFLAGS_OTHER})