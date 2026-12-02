# 递归查找src/server下所有cpp
file(GLOB_RECURSE SERVER_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/db/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/model/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/redis/*.cpp"
)

# 递归查找include/server下所有h和hpp
file(GLOB_RECURSE SERVER_HEADERS
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/include/server/*.h"
    "${PROJECT_SOURCE_DIR}/include/server/*.hpp"
)

add_executable(ChatServer
    ${SERVER_SOURCES}
    ${SERVER_HEADERS}
 "db/db.cpp"    "model/usermodel.cpp" "model/offlinemessagemodel.cpp" "model/friendmodel.cpp" 
"model/groupmodel.cpp" "redis/redis.cpp")

target_include_directories(ChatServer PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
    "${PROJECT_SOURCE_DIR}/include/server"
    "${PROJECT_SOURCE_DIR}/include/server/db"
    "${PROJECT_SOURCE_DIR}/include/server/model"
    "${PROJECT_SOURCE_DIR}/thirdparty"
    "${MUDUO_ROOT}/include"
    "/usr/include/mysql"
    "usr/local/include/hiredis"
)

target_link_libraries(ChatServer PRIVATE
    muduo_net
    muduo_base
    mysqlclient
    hiredis
    pthread
)